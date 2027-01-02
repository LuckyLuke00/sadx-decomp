"""Tests of the try loop in tools/llm.py: solve_function against a fake server, and the --tries, --try-tokens,
--prefix-feedback and --refuse-fakematch flags, with the kinds that tools/fakematch.py finds.

solve_function gets fakes for the file, the dossier and the builds. The fake server refuses a chat as too long for
its context when the case's rule says so, else replies with no code, so no try builds. run() returns the failures as
"<case> gives <found>, not <wanted>".
"""

import argparse
import contextlib
import io
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NamedTuple
from unittest import mock

import accesses
import fakematch
import llm
import llmclient
import names
import notes
import progress
import project
import stubpairs

ADDRESS = 0x00401000
PLAN = "1. The loop counts down.\n"  # a --recipes plan
PLAN_SECTION = f"{llm.RECIPE_LEAD}\n{PLAN}\n"  # PLAN in the first prompt
SIZE = 64  # bytes: small, so a try's reply limit stays MAX_TOKENS
FILE = "src/foo.c"
SEED = 5
MAX_TOKENS = 1500
TOO_LONG = "http://127.0.0.1:8080/v1/chat/completions answered 400: the request exceeds the available context size"
DIFF = ("---\n+++\n@@ -0x401000,4 +0x405900,4 @@\n"  # reccmp's diff: two instructions match, then one differs
        "0x401000 : sub esp, 0x10 \t(foo.c:31)\n"
        "0x401003 : push ebx\n"
        "0x401004 : -mov ebx, ecx\n"
        "         : +mov ebx, dword ptr [esi + 0x2c]\n"
        "0x401006 : ret\n\n"
        "0x00401000 foo: 80.00% match. Diff above (- original, + ours).")
IMAGE = range(0x400000, 0x800000)  # the fake exe's sections
KNOWN = {0x00450000, 0x00600008}  # a function and a byte of a global in the fake exe
DEBUG = 0x00402000  # a function that the fake tree builds with /Od
# the fake tree's globals: an int, a char, 16 ints, one of a struct the types header does not size, a pointer, and 153
# longs at 0x20ffe40, whose element 112 is at 0x2100000
TREE = fakematch.Tree(KNOWN.__contains__, {"g": "int g", "c": "unsigned char c", "big": "int big[16]",
                                           "s": "struct S s", "gp": "void *gp", "regs": "long regs[153]"},
                      names.Types(Path("no/types.h")), {DEBUG}.__contains__, {"regs": 0x20ffe40})


class Run(NamedTuple):
    seeds: list[int]  # the seed of each ask
    replies: int  # the asks that got a reply
    tries: int  # the tries that solve_function returns
    logged: list[int]  # the try numbers in its transcript
    limits: list[int]  # the max_tokens of each ask
    results: list[str]  # the result of each try in its transcript
    lasts: list[str]  # the last message of each ask
    best: float  # the best that solve_function returns
    kept: str  # the text that the file got last
    entries: list[dict]  # every line of its transcript
    live: list  # every line of its live file: the last try's header, its reply's pieces, then its result
    sent: list  # the messages after the system and first prompt of each ask that got a reply
    pending: bool  # the run waits for a batch reply (--replies)


class Ask(NamedTuple):
    seed: int
    refused: bool  # the server refused the chat as too long
    max_tokens: int
    last: str  # the content of its last message
    sent: list  # its messages after the system message and the first prompt


BASE_MESSAGES = 2  # the system message and the first prompt


def never_too_long(messages) -> bool:
    return False


def solved(tries, too_long, reply="no code", size=SIZE, **flags) -> Run:
    """A run of TRIES on a function of SIZE bytes against a server that refuses the chats for which TOO_LONG is
    true, else answers REPLY, or with a list of replies the next one, and its last one after the list. FLAGS
    override the run's other flags, such as stop_below=70."""
    asks, kept = [], []
    replies = [reply] if isinstance(reply, str) else reply

    def chat(config, messages, temperature, thinking, seed, on_text):
        refused = too_long(messages)
        asks.append(Ask(seed, refused, config["max_tokens"], messages[-1]["content"], messages[BASE_MESSAGES:]))
        if refused:
            raise llmclient.ServerError(TOO_LONG, 400)
        answered = sum(not ask.refused for ask in asks)
        text = replies[min(answered, len(replies)) - 1]
        on_text("content", text)
        return llmclient.Reply(text, "", {"prompt_tokens": 1, "completion_tokens": 1}, "stop")

    def first_prompt(config, file, address, types, count, extra, similar, notes):
        return f"{count} examples{notes}"

    fakes = {"read_source": lambda path: ('#include "decls.h"\n', False),
             "write_source": lambda path, text, crlf: kept.append(text), "snapshot": lambda paths: {},
             "tree_warnings": lambda config: set(), "load_types": lambda config: None, "first_prompt": first_prompt,
             "file_best": lambda *args: None, "decls": lambda config: ("", 0), "exe_contains": lambda: IMAGE.__contains__,
             "exe_literal": lambda: lambda address, width: None, "known_tree": lambda: TREE}
    settings = {**llmclient.DEFAULTS, "tables": None, "context": None, "temperature": 0.2, "think_on": None,
                "max_tokens": MAX_TOKENS}
    options = dict(settings=settings, system="", tries=tries, seed=SEED, structs=False, accesses=False, facts=False,
                   idioms=False, used_decls_only=False, tree_wins=False, stale_built_only=False, max_repeats=None,
                   give_up=False, stop_below=None, stop_first=None, try_tokens=None, think_max=None,
                   think_after=None, similar_examples=False, feedback_from=None, fence_prefill=False,
                   prefix_feedback=False, refuse_fakematch=False, recipes=None, twins=None, replies=None)
    args = argparse.Namespace(**{**options, **flags})
    with (tempfile.TemporaryDirectory() as folder, mock.patch.multiple(llm, **fakes),
          mock.patch.object(llmclient, "chat", chat), contextlib.redirect_stdout(io.StringIO())):
        transcript, live = Path(folder) / "transcript.jsonl", Path(folder) / "live.jsonl"
        with mock.patch.object(llm, "LIVE", live):
            result = llm.solve_function(args, FILE, ADDRESS, size, transcript)
        logged = [json.loads(line) for line in transcript.read_text(encoding="utf-8").splitlines()]
        shown = [json.loads(line) for line in live.read_text(encoding="utf-8").splitlines()] if live.exists() else []
    return Run([ask.seed for ask in asks], sum(not ask.refused for ask in asks), result["tries"],
               [entry["try"] for entry in logged if "try" in entry], [ask.max_tokens for ask in asks],
               [entry["result"] for entry in logged if "try" in entry], [ask.last for ask in asks], result["best"],
               kept[-1], logged, shown, [ask.sent for ask in asks if not ask.refused], result["pending"])


def stored_reply(body, number, store, too_long, replies) -> dict:
    """The reply of solved()'s fake server to ask NUMBER with BODY, as the batch worker's reply lands in STORE."""
    digest = llmclient.body_sha256(body)
    if too_long(body["messages"]):
        return {"sha256": digest, "error": {"status": 400, "text": TOO_LONG}}
    earlier = [json.loads((store / f"{ADDRESS:08x}-{n}.json").read_text(encoding="utf-8")) for n in range(1, number)]
    answered = sum("error" not in reply for reply in earlier) + 1
    return {"sha256": digest, "text": replies[min(answered, len(replies)) - 1], "reasoning": "",
            "usage": {"prompt_tokens": 1, "completion_tokens": 1}, "finish": "stop"}


def replayed(tries, too_long, reply="no code", tamper=False, **flags) -> tuple[Run, int, list]:
    """solved() with --replies: each run's request gets the reply of solved()'s fake server for the next run, until a
    run no longer waits. TAMPER changes the stored request digest of ask 1 before the last run. Returns the last
    run, the number of runs and the lines of mismatches.jsonl."""
    replies = [reply] if isinstance(reply, str) else reply
    with tempfile.TemporaryDirectory() as folder:
        store = Path(folder)
        (store / "replies").mkdir()
        for runs in range(1, 30):
            (store / "requests.jsonl").unlink(missing_ok=True)
            run = solved(tries, too_long, reply, replies=store, **flags)
            if not run.pending:
                break
            for line in (store / "requests.jsonl").read_text(encoding="utf-8").splitlines():
                request = json.loads(line)
                number = int(request["id"].rpartition("-")[2])
                answer = stored_reply(request["body"], number, store / "replies", too_long, replies)
                (store / "replies" / f"{request['id']}.json").write_text(json.dumps(answer), encoding="utf-8")
        if tamper:
            first = store / "replies" / f"{ADDRESS:08x}-1.json"
            first.write_text(json.dumps({**json.loads(first.read_text(encoding="utf-8")), "sha256": "0"}),
                             encoding="utf-8")
            run = solved(tries, too_long, reply, replies=store, **flags)
        mismatches = store / "mismatches.jsonl"
        lines = mismatches.read_text(encoding="utf-8").splitlines() if mismatches.exists() else []
    return run, runs, lines


def tries_of(run) -> list:
    """What each try of RUN's transcript did: its number, result, the messages it sent and its reply."""
    return [(entry["try"], entry["result"], entry["sent"], entry["reply"]) for entry in run.entries if "try" in entry]


def check_replies() -> list[str]:
    """--replies: a function solved over runs, one batch reply per run, ends with the same tries, results, messages
    and best as the same function asked live. A run that waits keeps the file as it was and asks no server. A reply
    whose request changed still answers, and mismatches.jsonl names it."""
    cases = [("feedback", 3, never_too_long, ["no code", "still no code", "no code at all"], {}),
             ("a history too long", 3, lambda messages: len(messages) > 2, "no code", {}),
             ("--fence-prefill", 2, never_too_long, "no code", {"fence_prefill": True}),
             ("a forbidden reply", 2, never_too_long,
              f"```cpp\n{llm.function_line(ADDRESS)}\nvoid Foo(void)\n{{\n\t__asm nop\n}}\n```", {})]
    failures = []
    for case, tries, too_long, reply, flags in cases:
        live = solved(tries, too_long, reply, **flags)
        run, runs, mismatches = replayed(tries, too_long, reply, **flags)
        wanted = (tries_of(live), live.tries, live.best, False, [])
        found = (tries_of(run), run.tries, run.best, run.pending, mismatches)
        if found != wanted:
            failures.append(f"{case} replayed gives {found}, not {wanted}")
        if runs != len(live.seeds) + 1:
            failures.append(f"{case} took {runs} runs, not one per ask plus the last ({len(live.seeds) + 1})")
    with tempfile.TemporaryDirectory() as folder:
        (Path(folder) / "replies").mkdir()
        waiting = solved(2, never_too_long, replies=Path(folder))
        found = (waiting.pending, waiting.seeds, waiting.kept, waiting.tries)
        if found != (True, [], '#include "decls.h"\n', 0):
            failures.append(f"a run with no stored reply gives {found}, not (True, [], the old file, 0 tries)")
        # try 1 scores 80% and try 2 waits: the file stays as it was until the run that ends the function
        request = json.loads((Path(folder) / "requests.jsonl").read_text(encoding="utf-8"))
        answer = stored_reply(request["body"], 1, Path(folder) / "replies", never_too_long, [cpp("\treturn 0;")])
        (Path(folder) / "replies" / f"{request['id']}.json").write_text(json.dumps(answer), encoding="utf-8")
        with mock.patch.object(llm.Bench, "build", lambda self, decls, func: llm.Build(decls, func, "", 80.0, DIFF)):
            scored = solved(2, never_too_long, replies=Path(folder))
        found = (scored.pending, scored.results, scored.kept)
        if found != (True, ["80.00%"], '#include "decls.h"\n'):
            failures.append(f"a run that waits after an 80% try gives {found}, not (True, ['80.00%'], the old file)")
    run, _, mismatches = replayed(2, never_too_long, tamper=True)
    if (run.pending, [json.loads(line)["id"] for line in mismatches]) != (False, [f"{ADDRESS:08x}-1"]):
        failures.append(f"a changed request gives pending {run.pending} and mismatches {mismatches}")
    return failures


def check_too_long() -> list[str]:
    """A chat too long for the server is asked again shorter with the same seed, as the same try: first without the
    history, then with one example fewer. A run gives up when even the first prompt without examples is too long,
    and then it made no try."""
    full = f"{llm.EXAMPLES} examples"
    cases = [("a first prompt too long", 2, lambda messages: messages[1]["content"] == full,
              ([SEED + 1, SEED + 1, SEED + 2], 2, 2, [1, 2])),
             ("a history too long", 3, lambda messages: len(messages) > 2,
              ([SEED + 1, SEED + 2, SEED + 2, SEED + 3, SEED + 3], 3, 3, [1, 2, 3])),
             ("every prompt too long", 2, lambda messages: True, ([SEED + 1] * (llm.EXAMPLES + 1), 0, 0, []))]
    failures = []
    for case, tries, too_long, wanted in cases:
        found = solved(tries, too_long)[:4]
        if found != wanted:
            failures.append(f"{case} gives {found}, not {wanted}")
    return failures


def check_thinks() -> list[str]:
    """A try thinks after STUCK_TRIES stale tries, or after the --think-after N tries, and never when the server has
    no think_on settings."""
    think_on, failures = {"think_on": {"max_tokens": 1}}, []
    cases = [("a fresh try", (0, 0, think_on), False), ("a stuck try", (llm.STUCK_TRIES, 3, think_on), True),
             ("--think-after 0, try 1", (0, 0, think_on, 0), True),
             ("--think-after 1, try 1", (0, 0, think_on, 1), False),
             ("--think-after 1, try 2", (0, 1, think_on, 1), True),
             ("--think-after 0, no think_on", (0, 0, {"think_on": None}, 0), False)]
    for case, arguments, wanted in cases:
        if llm.thinks(*arguments) != wanted:
            failures.append(f"{case} gives {not wanted}, not {wanted}")
    return failures


def check_stop_below() -> list[str]:
    """--stop-below P ends a run after STOP_AFTER tries when the best is below P%, --stop-first P after the first
    try. Here no try builds, so the best is 0%: P 70 or 50 stops it, P 0 does not, and a run of fewer tries ends as
    before."""
    cases = [("--stop-below 70", 3, {"stop_below": 70.0}, llm.STOP_AFTER), ("no --stop-below", 3, {}, 3),
             ("--stop-below 0", 3, {"stop_below": 0.0}, 3), ("--stop-below 70 --tries 1", 1, {"stop_below": 70.0}, 1),
             ("--stop-first 50", 3, {"stop_first": 50.0}, 1), ("--stop-first 0", 3, {"stop_first": 0.0}, 3)]
    failures = []
    for case, tries, flags, wanted in cases:
        found = solved(tries, never_too_long, **flags).tries
        if found != wanted:
            failures.append(f"{case} gives {found} tries, not {wanted}")
    return failures


def check_feedback_from() -> list[str]:
    """--feedback-from P: a try after the first sees the best try and its feedback only when the best so far is P% or
    more, else it gets the first prompt again. Here no try builds, so the best is 0%: P 101 asks the first prompt
    every time, P 0 and no flag send the feedback."""
    first = f"{llm.EXAMPLES} examples"
    cases = [("--feedback-from 101", {"feedback_from": 101.0}, [first, first, first]),
             ("--feedback-from 0", {"feedback_from": 0.0}, [first, "feedback", "feedback"]),
             ("no --feedback-from", {}, [first, "feedback", "feedback"])]
    failures = []
    for case, flags, wanted in cases:
        found = [last if last == first else "feedback" for last in solved(3, never_too_long, **flags).lasts]
        if found != wanted:
            failures.append(f"{case} gives {found}, not {wanted}")
    return failures


def check_sent_log() -> list[str]:
    """Each try's transcript line logs as "sent" the messages after the first prompt that the server got for that
    try: none for try 1, the feedback turns after it, the prefill too. A try the server refused as too long logs
    nothing, and the shorter ask that follows logs its own messages."""
    cases = [("feedback", 3, never_too_long, {}), ("--feedback-from 101", 3, never_too_long, {"feedback_from": 101.0}),
             ("--fence-prefill", 2, never_too_long, {"fence_prefill": True}),
             ("a history too long", 3, lambda messages: len(messages) > 2, {})]
    failures, runs = [], {}
    for case, tries, too_long, flags in cases:
        runs[case] = run = solved(tries, too_long, **flags)
        logged = [entry.get("sent") for entry in run.entries if "try" in entry]
        if logged != run.sent or len(logged) != run.replies:
            failures.append(f"{case} logs {logged}, not {run.sent}")
    if runs["feedback"].sent[1] == []:
        failures.append("feedback: try 2 got no feedback turns, so the check proves nothing")
    if runs["--fence-prefill"].sent[0] == []:
        failures.append("--fence-prefill: try 1 got no prefill, so the check proves nothing")
    return failures


def check_fence_prefill() -> list[str]:
    """--fence-prefill ends each ask of a try that does not think with an assistant message that opens the cpp block,
    and the try's reply starts with that opening. A thinking try asks without it."""
    think_on = {"think_on": {"max_tokens": 1}}
    cases = [("--fence-prefill", {"fence_prefill": True}, {}, llm.FENCE, llm.FENCE + "no code"),
             ("--fence-prefill on a thinking try", {"fence_prefill": True, "think_after": 0}, think_on, "1 examples",
              "no code"),
             ("no --fence-prefill", {}, {}, "1 examples", "no code")]
    failures = []
    for case, flags, server, last, reply in cases:
        with mock.patch.object(llm, "EXAMPLES", 1):
            run = solved(1, never_too_long, settings={"tables": None, "context": None, "temperature": 0.2,
                                                      "think_on": None, "max_tokens": MAX_TOKENS, **server}, **flags)
        found = (run.lasts, [entry["reply"] for entry in run.entries if "try" in entry])
        if found != ([last], [reply]):
            failures.append(f"{case} gives {found}, not {([last], [reply])}")
    return failures


def check_try_tokens() -> list[str]:
    """--try-tokens sets each try's max_tokens in turn, and its last value holds for the tries after it. A chat too
    long for the server is the same try again, so it keeps that try's limit. Without the flag every try gets 3
    tokens per byte of the function, at least the config's max_tokens and at most 4000."""
    full = f"{llm.EXAMPLES} examples"
    cases = [("--try-tokens 600,1000", 3, never_too_long, {"try_tokens": [600, 1000]}, SIZE, [600, 1000, 1000]),
             ("--try-tokens 600,1000 and a first prompt too long", 2, lambda messages: messages[1]["content"] == full,
              {"try_tokens": [600, 1000]}, SIZE, [600, 600, 1000]),
             ("--try-tokens 600,1000 for 2000 bytes", 2, never_too_long, {"try_tokens": [600, 1000]}, 2000,
              [600, 1000]),
             ("no --try-tokens", 2, never_too_long, {}, SIZE, [MAX_TOKENS, MAX_TOKENS]),
             ("no --try-tokens for 900 bytes", 2, never_too_long, {}, 900, [2700, 2700]),
             ("no --try-tokens for 2000 bytes", 2, never_too_long, {}, 2000, [4000, 4000])]
    failures = []
    for case, tries, too_long, flags, size, wanted in cases:
        found = solved(tries, too_long, size=size, **flags).limits
        if found != wanted:
            failures.append(f"{case} gives the limits {found}, not {wanted}")
    return failures


def check_forbidden_reply() -> list[str]:
    """A reply with inline assembly or a pragma gets no build, so it can never match. Its try names the word, and the
    next prompt says that it is not allowed. The same reply again is a repeat of that try."""
    failures = []
    for word, line in [("__asm", "\t__asm nop"), ("#pragma", '#pragma optimize("", off)')]:
        reply = f"```cpp\n{llm.function_line(ADDRESS)}\nvoid Foo(void)\n{{\n{line}\n}}\n```"
        builds = []
        with mock.patch.object(llm.Bench, "build", lambda self, *args: builds.append(args)):
            run = solved(2, never_too_long, reply)
        found = (run.results, len(builds), "are not allowed" in run.lasts[-1])
        wanted = ([f"used `{word}`, not allowed", "repeated try 1"], 0, True)
        if found != wanted:
            failures.append(f"a reply with {word} gives {found}, not {wanted}")
    return failures


def parsed(argv, name):
    """The flag NAME that llm.py gets from the arguments ARGV, or argparse's exit code when it refuses them."""
    with mock.patch.object(sys, "argv", ["llm.py", *argv]), contextlib.redirect_stderr(io.StringIO()):
        try:
            return getattr(llm.parse_args(), name)
        except SystemExit as error:
            return f"exit {error.code}"


def check_tries_flag() -> list[str]:
    """--tries takes 1 or more. Less stops at argparse's error, before a run that would make no try. --try-tokens
    takes a comma-separated list of the same."""
    cases = [("--tries 1", ["solve", "--tries", "1", FILE, "0x00401000"], "tries", 1),
             ("--tries 0", ["solve", "--tries", "0", FILE, "0x00401000"], "tries", "exit 2"),
             ("bench --tries -1", ["bench", "--tries", "-1"], "tries", "exit 2"),
             ("--try-tokens 600,1000", ["bench", "--try-tokens", "600,1000"], "try_tokens", [600, 1000]),
             ("--try-tokens 600,0", ["bench", "--try-tokens", "600,0"], "try_tokens", "exit 2")]
    failures = []
    for case, argv, name, wanted in cases:
        found = parsed(argv, name)
        if found != wanted:
            failures.append(f"{case} gives {found!r}, not {wanted!r}")
    return failures


def check_prefix_feedback() -> list[str]:
    """--prefix-feedback adds how many instructions match from the function's start to the first difference: the
    diff's unmarked lines before the first marked one. It adds nothing when the diff's first hunk starts after the
    function's start, since the diff leaves out the lines before it, nor when no line differs. Without the flag the
    feedback has no such line."""
    note = "The first 2 instructions match; the first difference is instruction 3.\n"
    plain = llm.feedback(80.0, DIFF, ADDRESS, set())
    later = DIFF.replace("@@ -0x401000", "@@ -0x401030")
    first = DIFF.replace("0x401000 : sub esp, 0x10 \t(foo.c:31)\n0x401003 : push ebx\n", "")
    same = "---\n+++\n@@ -0x401000,1 +0x405900,1 @@\n0x401000 : ret\n"
    reply = f"```cpp\n{llm.function_line(ADDRESS)}\nvoid Foo(void)\n{{\n}}\n```"
    with mock.patch.object(llm.Bench, "build", lambda self, decls, func: llm.Build(decls, func, "", 80.0, DIFF)):
        asked = {flag: solved(2, never_too_long, reply, prefix_feedback=flag).lasts[-1] for flag in (True, False)}
    cases = [("the flag on", llm.feedback(80.0, DIFF, ADDRESS, set(), None, True),
              plain.replace("Reply with", note + "Reply with")),
             ("the flag off", "instructions match" in plain, False),
             ("a first hunk after the function's start", llm.feedback(80.0, later, ADDRESS, set(), None, True),
              llm.feedback(80.0, later, ADDRESS, set())),
             ("a difference in the first instruction", "The first 0 instructions match; the first difference is "
              "instruction 1.\n" in llm.feedback(80.0, first, ADDRESS, set(), None, True), True),
             ("no line that differs", llm.feedback(100.0, same, ADDRESS, set(), None, True),
              llm.feedback(100.0, same, ADDRESS, set())),
             ("the flag on in a run", note in asked[True], True),
             ("the flag off in a run", note in asked[False], False),
             ("--prefix-feedback", parsed(["solve", "--prefix-feedback", FILE, "0x00401000"], "prefix_feedback"), True),
             ("no --prefix-feedback", parsed(["solve", FILE, "0x00401000"], "prefix_feedback"), False)]
    return [f"{case} gives {found!r}, not {wanted!r}" for case, found, wanted in cases if found != wanted]


def noted_prompt(files, *flags) -> str:
    """The first prompt of a run whose note folder holds FILES, name: text, at ADDRESS. Each of FLAGS, as recipes,
    names the folder."""
    with tempfile.TemporaryDirectory() as folder:
        (Path(folder) / llm.hexa(ADDRESS)).mkdir()
        for name, text in files.items():
            (Path(folder) / llm.hexa(ADDRESS) / name).write_text(text, encoding="utf-8")
        return solved(1, never_too_long, **{flag: Path(folder) for flag in flags}).lasts[0]


def check_recipes() -> list[str]:
    """--recipes DIR puts the plan in DIR/ADDRESS/recipe.md into the first prompt, after its lead line. A function
    with no plan file gets the prompt without one."""
    cases = [("a plan", noted_prompt({"recipe.md": PLAN}, "recipes"), f"{llm.EXAMPLES} examples{PLAN_SECTION}"),
             ("no plan file", noted_prompt({}, "recipes"), f"{llm.EXAMPLES} examples")]
    return [f"the first prompt with {case} is {found!r}, not {wanted!r}" for case, found, wanted in cases
            if found != wanted]


def check_twins() -> list[str]:
    """--twins DIR puts DIR/ADDRESS/twin.md into the first prompt after its lead line, and after a --recipes plan. A
    function with no twin file, or an empty one, gets the prompt without one."""
    twin = "int f() { return 1; }"
    cases = [("a plan and a twin", noted_prompt({"recipe.md": PLAN, "twin.md": twin + "\n"}, "recipes", "twins"),
              f"{llm.EXAMPLES} examples{PLAN_SECTION}{llm.TWIN_LEAD}\n{twin}\n\n"),
             ("no twin file", noted_prompt({}, "twins"), f"{llm.EXAMPLES} examples"),
             ("an empty twin file", noted_prompt({"twin.md": " \n"}, "twins"), f"{llm.EXAMPLES} examples")]
    return [f"the first prompt with {case} is {found!r}, not {wanted!r}" for case, found, wanted in cases
            if found != wanted]


def cpp(*body) -> str:
    """A reply with the function `int Foo(void)` whose body is the lines BODY."""
    return "\n".join(["```cpp", llm.function_line(ADDRESS), "int Foo(void)", "{", *body, "}", "```"])


def check_refuse_fakematch() -> list[str]:
    """--refuse-fakematch: a 100% try with a fakematch line does not end the run. Its note names the line, and the
    run asks again. A later clean 100% ends the run and stays in the file. When none comes, the file keeps the best
    plain-C try, or the first refused try when no plain-C try scored, and the run's best is that try's. A refused
    match counts as 100 for --stop-below. Without the flag the first 100% ends the run."""
    dirty, other, clean = (cpp("\treturn *(int *)0x00500000;"), cpp("\treturn *(int *)0x00500004;"),
                           cpp("\treturn Bar;"))
    partial = cpp("\treturn Baz;")
    code = "\n".join(llm.parse_reply(dirty, ADDRESS)[1])

    def build(self, decls, func):
        return llm.Build(decls, func, "\n".join(func), 80.0 if "Baz" in "\n".join(func) else 100.0, "")

    with mock.patch.object(llm.Bench, "build", build):
        off = solved(3, never_too_long, dirty)
        refused = solved(3, never_too_long, [dirty, other], refuse_fakematch=True)
        then_clean = solved(3, never_too_long, [dirty, clean], refuse_fakematch=True)
        partial_first = solved(3, never_too_long, [partial, dirty, other], refuse_fakematch=True)
        stop_below = solved(3, never_too_long, ["no code", dirty, other], refuse_fakematch=True, stop_below=70.0)
    note = "`return *(int *)0x00500000;` (raw_address)"
    cases = [("the flag off", (off.tries, off.kept), (1, code)),
             ("every try refused", (refused.tries, refused.results, refused.best, refused.kept),
              (3, ["100.00%", "100.00%", "repeated try 2"], 100.0, code)),
             ("the refused lines in the transcript", [e.get("refused") for e in refused.entries if "try" in e][:2],
              [[["raw_address", "return *(int *)0x00500000;"]], [["raw_address", "return *(int *)0x00500004;"]]]),
             ("the next prompt", [note in last for last in refused.lasts[1:2]], [True]),
             ("the kept refused try", {"kept_refused": True} in refused.entries, True),
             ("a clean try after a refused one", (then_clean.tries, then_clean.kept.strip().split("\n")[-2]),
              (2, "\treturn Bar;")),
             ("no kept refused try after a clean one", {"kept_refused": True} in then_clean.entries, False),
             ("a plain-C try below 100% before refused ones", (partial_first.tries, partial_first.results,
                                                               partial_first.best,
                                                               partial_first.kept.strip().split("\n")[-2],
                                                               {"kept_refused": True} in partial_first.entries),
              (3, ["80.00%", "100.00%", "100.00%"], 80.0, "\treturn Baz;", False)),
             ("--stop-below 70", stop_below.tries, 3),
             ("--refuse-fakematch", parsed(["solve", "--refuse-fakematch", FILE, "0x00401000"], "refuse_fakematch"),
              True),
             ("no --refuse-fakematch", parsed(["solve", FILE, "0x00401000"], "refuse_fakematch"), False)]
    return [f"{case} gives {found!r}, not {wanted!r}" for case, found, wanted in cases if found != wanted]


def check_fn_trick() -> list[str]:
    """check.py fn's line for a function at 100% only through a trick: score reads 100 and fn_tricks the tricks. A
    floor with a trick is no floor. A try with a trick that fakematch does not see is refused as a trick even
    without --refuse-fakematch: its note names the trick, and a later clean 100% ends the run and stays in the file."""
    trick = ("0x00401000 Foo: 100%, but only through a trick (volatile, __declspec(noinline)). It does not count as "
             "matched until it is plain C.")
    clean = "0x00401000 Foo: 100% match."
    tricked, plain = cpp("\tvolatile int x = 0;", "\treturn x;"), cpp("\treturn 0;")

    def build(self, decls, func):
        return llm.Build(decls, func, "\n".join(func), 100.0, trick if "volatile" in "\n".join(func) else clean)

    with (mock.patch.object(llm, "decls", lambda config: ("", False)),
          mock.patch.object(llm, "run_check", lambda *args: (trick + "\n", 1))):
        scored = llm.score({}, ADDRESS)[0]
    with mock.patch.object(llm.Bench, "build", build):
        refused = solved(3, never_too_long, [tricked, plain])
    floor = "int Foo(void)\n{\n\treturn 0;\n}"
    text = f"{llm.function_line(ADDRESS)}\n{floor}\n"
    cases = [("the score of a trick line", scored, 100.0),
             ("the tricks", llm.fn_tricks(trick, ADDRESS), "volatile, __declspec(noinline)"),
             ("the tricks of another function", llm.fn_tricks(trick, ADDRESS + 16), None),
             ("the tricks of a clean line", llm.fn_tricks(clean, ADDRESS), None),
             ("a floor with a trick", llm.file_best(lambda text: (100.0, trick), text, ADDRESS, set(), None), None),
             ("a clean floor", llm.file_best(lambda text: (100.0, clean), text, ADDRESS, set(), None).percent, 100.0),
             ("a trick, then a clean try", (refused.tries, refused.results, refused.best,
                                            refused.kept.strip().split("\n")[-2]),
              (2, ["100.00%", "100.00%"], 100.0, "\treturn 0;")),
             ("the refused tricks in the transcript", [e.get("refused") for e in refused.entries if "try" in e],
              [[["trick", "volatile"], ["trick", "__declspec(noinline)"]], None]),
             ("the next prompt", "`volatile` (trick)" in refused.lasts[1], True)]
    return [f"{case} gives {found!r}, not {wanted!r}" for case, found, wanted in cases if found != wanted]


def check_fakematch_kinds() -> list[str]:
    """fakematch.found finds each kind on its line, and not on a plain line like it."""
    cases = [("raw_address", ["\treturn *(int *)0x00500000;"], "return *(int *)0x00500000;",
              ["\treturn *(int *)0x00900000;"]),
             ("raw_address", ["\treturn *(int *)(x * 0x1c + 0x00500000);"], "return *(int *)(x * 0x1c + 0x00500000);",
              ["\treturn *(int *)(x * 0x1c + 0x00900000);"]),
             ("raw_address", ["\treturn *(char *)((char *)(x * 0x14) + 0x00500000);"],
              "return *(char *)((char *)(x * 0x14) + 0x00500000);",
              ["\treturn *(char *)((char *)(x * 0x14) + 0x00900000);"]),
             ("raw_address", ["\treturn (int)((char *)p[x] + 0x00500000);"], "return (int)((char *)p[x] + 0x00500000);",
              ["\treturn (int)((char *)p[x] + 0x00900000);"]),
             ("raw_address", ["\treturn (int)((char *)g + 0x00500000);"], "return (int)((char *)g + 0x00500000);",
              ["\treturn (int)((char *)gp + 0x00500000);", "\treturn (int)((char *)p + 0x00500000);"]),
             ("raw_address", ["\tint q = x;", "\treturn (int)((char *)q + 0x00500000);"],
              "return (int)((char *)q + 0x00500000);",
              ["\tstruct task *tp,", "\t\t*q = (struct task *)p;",
               "\treturn (int)((char *)q + 0x00500000) + (int)tp;"]),
             ("raw_address", ["\tint", "\t\tq = x;", "\treturn (int)((char *)q + 0x00500000);"],
              "return (int)((char *)q + 0x00500000);",
              ["\tstruct task", "\t\t*q = (struct task *)p;", "\treturn (int)((char *)q + 0x00500000);"]),
             ("raw_address", ["\tx = 0x00500000 + (int)p[0] * 0xc;"], "x = 0x00500000 + (int)p[0] * 0xc;",
              ["\tx = 0x00900000 + (int)p[0] * 0xc;"]),
             ("raw_address", ["\treturn x * 0x1c + 0x00500000;"], "return x * 0x1c + 0x00500000;",
              ["\treturn x * 0x1c + 0x00900000;"]),
             ("raw_address", ["\tp[1] = 0x450000;"], "p[1] = 0x450000;", ["\tp[1] = 0x450010;"]),
             ("raw_address", ["\treturn 6291464;"], "return 6291464;", ["\treturn 6291460;"]),
             ("index_game", ["\treturn *(&p[1] - 1);"], "return *(&p[1] - 1);", ["\treturn p[0] & 1;"]),
             ("neighbor_address", ["\treturn *(&p + 1);"], "return *(&p + 1);", ["\treturn *(p + 1);"]),
             ("neighbor_address", ["\treturn (&x)[1];"], "return (&x)[1];", ["\treturn (x & 1) + 1;"]),
             ("neighbor_address", ["\tp = &x - 0x2;"], "p = &x - 0x2;", ["\tp = &x;"]),
             ("neighbor_address", ["\treturn *(int *)((char *)&g + p[0] * 4);"],
              "return *(int *)((char *)&g + p[0] * 4);", ["\treturn *(int *)((char *)&x + p[0] * 4);"]),
             ("neighbor_address", ["\t*(short *)(Foo() * 0xe + (char *)&g + x * 2 + 2) = 4;"],
              "*(short *)(Foo() * 0xe + (char *)&g + x * 2 + 2) = 4;",
              ["\t*(short *)(Foo() * 0xe, (char *)&g + x * 2 + 2) = 4;"]),
             ("neighbor_address", ["\tFoo((int)&g + 4);"], "Foo((int)&g + 4);", ["\tFoo((int)&g + 3);"]),
             ("neighbor_address", ["\treturn *((char *)&g - 1);"], "return *((char *)&g - 1);",
              ["\treturn *((short *)&g + 1);"]),
             ("neighbor_address", ["\treturn *((int *)&g + 1);"], "return *((int *)&g + 1);",
              ["\treturn *(float *)((char *)&big + 0x20);"]),
             ("neighbor_address", ["\treturn *((char *)&c + 1);"], "return *((char *)&c + 1);",
              ["\treturn *((char *)&s + 0x40);"]),
             ("neighbor_address", ["\treturn *(int *)((char *)&big + x * 0x40 + 4);"],
              "return *(int *)((char *)&big + x * 0x40 + 4);", ["\treturn *(int *)((char *)&big + x * 4 + 2);"]),
             ("foreign_step", ["\treturn *(int *)((char *)&big[0] + x * 6);"],
              "return *(int *)((char *)&big[0] + x * 6);", ["\treturn *(int *)((char *)&big[0] + x * 8);"]),
             ("foreign_step", ["\treturn *(int *)((char *)&big + x * 6);"], "return *(int *)((char *)&big + x * 6);",
              ["\treturn *(int *)((char *)&big + x * 2);", "\treturn *(int *)((char *)&g + x);"]),
             ("foreign_step", ["\treturn *(int *)(x * 6 + (char *)big);"], "return *(int *)(x * 6 + (char *)big);",
              ["\treturn *(int *)(x * 8 + (char *)big);"]),
             ("foreign_step", ["\treturn *(int *)((char *)big + x * 6);"], "return *(int *)((char *)big + x * 6);",
              ["\treturn *(int *)((char *)big + x * 8);", "\treturn *(int *)((char *)big[0] + x * 6);",
               "\treturn *(int *)((char *)p + x * 6);"]),
             ("neighbor_address", ["\treturn *(&big[15] + x);"], "return *(&big[15] + x);",
              ["\treturn *(&big[14] + x);"]),
             ("neighbor_address", ["\treturn *(&big[0x10] + x);"], "return *(&big[0x10] + x);",
              ["\treturn (int)(&p[15] + x);"]),
             ("address_pun", ["\treturn *(float *)(big + 4);"], "return *(float *)(big + 4);",
              ["\treturn *(int *)(big + 4);", "\treturn *(float *)(p + 4);", "\treturn *(float *)(big + x);"]),
             ("address_pun", ["\treturn *(int *)&x;"], "return *(int *)&x;", ["\treturn *p;"]),
             ("address_pun", ["\treturn (*(int (*)[1])&x)[0];"], "return (*(int (*)[1])&x)[0];", ["\treturn p[0];"]),
             ("address_pun", ["\t*(void (**)(struct task *))(void *)(&tp->dest) = f;"],
              "*(void (**)(struct task *))(void *)(&tp->dest) = f;", ["\t*(void (**)(struct task *))tp->dest = f;"]),
             ("address_pun", ["\t*(int *)(void *)&tp->x = 1;"], "*(int *)(void *)&tp->x = 1;",
              ["\t*(int *)(void *)tp->x = 1;"]),
             ("address_pun", ["\treturn *(int *)(&p[x]);"], "return *(int *)(&p[x]);",
              ["\treturn *(int *)(p + x);", "\treturn *(int *)p;"]),
             ("cast_call", ["\t((void (*)(int))Foo)(x);"], "((void (*)(int))Foo)(x);", ["\tFoo(p, x);"]),
             ("cast_call", ["\t(*(void (*)(int))Foo)(x);"], "(*(void (*)(int))Foo)(x);", ["\t(*Foo)(p, x);"]),
             ("cast_call", ["\t((Bar)Foo)(x);"], "((Bar)Foo)(x);", ["\t(*(void (*)(int))p->f)(x);"]),
             ("cast_call", ["\treinterpret_cast<void (__cdecl *)(int)>(&Foo)(x);"],
              "reinterpret_cast<void (__cdecl *)(int)>(&Foo)(x);", ["\treinterpret_cast<int *>(p)[0] = x;"]),
             ("address_pun", ["\treinterpret_cast<int *>(&x)[0] = 1;"], "reinterpret_cast<int *>(&x)[0] = 1;",
              ["\treinterpret_cast<int *>(p)[0] = 1;"]),
             ("cast_call", ["\t((void (*)(int))(Foo))(x);"], "((void (*)(int))(Foo))(x);", ["\t((Foo))(p, x);"]),
             ("constant_test", ["\tif (0) x = 1;"], "if (0) x = 1;", ["\twhile (1) x++;"]),
             ("empty_statement", ["\twhile (x) ;"], "while (x) ;", ["\tdo", "\t{", "\t\tx--;", "\t}", "\twhile (x);"]),
             ("empty_statement", ["\tif (Bar(x)) ;"], "if (Bar(x)) ;", ["\tif (x)", "\t\tfor (;;) ;"]),
             ("empty_statement", ["\tfor (x = 0; x < sizeof(g); x++) ;"], "for (x = 0; x < sizeof(g); x++) ;",
              ["\twhile (Bar(x)) ;", "\tfor (; Bar(x); ) ;", "\twhile (Bar(x))", "\t\t;"]),
             ("empty_block", ["\tif (x)", "\t{", "\t}", "\telse", "\t\tx = 1;"], "{",
              ["\tif (x)", "\t{", "\t\tx = 1;", "\t}"]),
             ("empty_block", ["\tif (x)", "\t{", "\t}", "\telse", "\t\tx = 1;"], "{",
              ["\tif (x)", "\t\twhile (1)", "\t\t{", "\t\t}"]),
             ("empty_block", ["\tif (Bar(x))", "\t{}"], "{}", ["\twhile (Bar(x))", "\t{", "\t}", "\twhile (Bar(x))", "\t{}"]),
             ("empty_block", ["\twhile (x) { }"], "while (x) { }", ["\twhile (Bar(x)) {}", "\twhile (1) {", "\t}"]),
             ("empty_block", ["\twhile (x) {", "\t}"], "while (x) {", ["\twhile (x) {", "\t\tx--;", "\t}"]),
             ("unused_local", ["\tint y;", "\treturn x;"], "y", ["\tint y = x;", "\treturn y;"]),
             ("unused_local", ["\tint *y = p->y;", "\treturn x;"], "y", ["\tint *y = p->y;", "\treturn *y;"]),
             ("unused_local", ["\tint y; int z;", "\treturn z;"], "y", ["\tint y; int z;", "\treturn y + z;"]),
             ("unused_local", ["\tint y;", "\treturn x;"], "y", ["\tgx = x;"]),
             ("unused_local", ["\tint y;", "\tstatic const struct", "\t{", "\t\tint a;", "\t} s[] = {", "\t\t{ 1 },",
                               "\t};", "\treturn s[x].a;"], "y",
              ["\tstatic const struct", "\t{", "\t\tint a;", "\t\tfloat b;", "\t} s[] = {", "\t\t{ 1, 2.0f },", "\t};",
               "\treturn s[x].a;"]),
             ("self_assignment", ["\tp[0] = p[0];"], "p[0] = p[0];", ["\tp[0] = p[1];"]),
             ("self_assignment", ["\tq->a.b = q->a.b;"], "q->a.b = q->a.b;", ["\tq->a.b = q->a.b + 1;"]),
             ("unused_label", ["\tfld:", "\treturn x;"], "fld:",
              ["\tfld:", "\tif (x--)", "\t\tgoto fld;", "\treturn x;"]),
             ("unused_label", ["\tend:", "\treturn x;"], "end:",
              ["\t__asm", "\t{", "\t\tor edx, edx", "\t\tje end", "\t\tnop", "\tend:", "\t}"]),
             ("unused_label", ["\tdone:", "\treturn x;"], "done:",
              ["\tswitch (x)", "\t{", "\tdefault:", "\t\treturn 1;", "\t}", "\treturn x;"]),
             ("forced_call", ["\tvoid (*f)(int) = Bar;", "\tf(x);"], "void (*f)(int) = Bar;",
              ["\tvoid (*f)(int) = Bar;", "\tif (x)", "\t\tf = Baz;", "\tf(x);"]),
             ("forced_call", ["\tint (*f)();", "\tf = &Bar;", "\treturn (*f)();"], "int (*f)();",
              ["\tint (*f)() = g;", "\treturn f();"]),
             ("forced_call", ["\tint (__cdecl *f)(int) = Bar;", "\treturn f(x) + f(1);"],
              "int (__cdecl *f)(int) = Bar;", ["\tint (*f)() = Bar;", "\tp[0] = (int)f;", "\treturn f();"]),
             ("address_number", ["\tFoo((int)&DAT_04000002, x);"], "Foo((int)&DAT_04000002, x);",
              ["\tFoo((int)&DAT_0400000c, x);"]),
             ("lone_conditional", ["\tp ? Foo(p, x) : 0;"], "p ? Foo(p, x) : 0;",
              ["\tx = p ? Foo(p, x) : 0;", "\tFoo(p, x > 1 ? x : 1);", "\treturn x == 1 ? 2 : 3;"]),
             ("lone_conditional", ["\tx == 1 ? Foo(p, 1) : Foo(p, 2);"], "x == 1 ? Foo(p, 1) : Foo(p, 2);",
              ["\tx <<= x > 1 ? 1 : 2;", "\tx += x != 1 ? 1 : 2;"])]
    unnamed = {case[0] for case in cases} - {*llm.PLAIN_FORMS}
    failures = [f"PLAIN_FORMS has no text for {kind}" for kind in sorted(unnamed)]
    for kind, hit, line, plain in cases:
        for body, wanted in ((hit, [(kind, line)]), (plain, [])):
            func = [llm.function_line(ADDRESS), "int Foo(int *p, int x)", "{", *body, "}"]
            found = fakematch.found(func, 1, IMAGE.__contains__, TREE)
            if found != wanted:
                failures.append(f"{kind}: {body} gives {found}, not {wanted}")
    return failures


def check_note_places() -> list[str]:
    """notes.tagged_problems accepts a FOLD note above any function definition, and a PLACEHOLDER note above the #define,
    the inline function, the template or the class method that it names, and nothing else."""
    fold, holder = notes.FOLD_NOTE.format("b.c", "0x00500000"), "// PLACEHOLDER: UNKNOWN_X: likely a macro."
    cases = [([fold, "static void Mine(int a)", "{"], []), ([fold, "struct s *Mine(int a, int b)", "{"], []),
             ([fold, "void Mine(int a);"], [1]), ([fold, "static int DAT_00500000;"], [1]),
             ([fold, "// FUNCTION: SADX 0x00401000", "void Mine(int a)"], [1]),
             ([holder, "#define UNKNOWN_X(a) (a)"], []), ([holder, "static __inline int UNKNOWN_X(int a)", "{"], []),
             ([holder, "inline struct s *UNKNOWN_X()", "{"], []),
             ([holder, "template <class T> inline T UNKNOWN_X(T a)", "{"], []),
             (["\t" + holder, "\tint UNKNOWN_X(const int& a) const", "\t{"], []),
             ([holder, "static __inline int UNKNOWN_X(int a);"], [1]), ([holder, "\ta = UNKNOWN_X(b);"], [1]),
             ([holder, "static __inline int Mine(int a)"], [1]),
             ([holder, "int UNKNOWN_X;"], [1])]
    failures = []
    for lines, wanted in cases:
        found = [number for number, _ in notes.tagged_problems("\n".join(lines))]
        if found != wanted:
            failures.append(f"tagged_problems flags the lines {found} of {lines}, not {wanted}")
    return failures


def check_debug_kinds() -> list[str]:
    """In a function that builds with /Od, a self-assignment is plain C: x = x; loads and stores. An unused local
    still counts there, as do the other kinds. One with a start value does not: /Od keeps its store. Nor does the
    empty body of an if, for or while: /Od keeps the test and the jump. Nor does do { ... } while (0) with a break or
    a return of its own. A lone ; and an empty block with no head still count. fakematch.debug_test reads the
    /Od flag of the function's codegen group."""
    cases = [(["\tp[0] = p[0];"], []), (["\tint y;", "\treturn x;"], [("unused_local", "y")]),
             (["\tfloat y = 0.0f;", "\treturn x;"], []), (["\tint y; int z = x;", "\treturn x;"], [("unused_local", "y")]),
             (["\tif (0) x = 1;"], [("constant_test", "if (0) x = 1;")]),
             (["\tdo", "\t{", "\t\tif (x)", "\t\t{", "\t\t\tbreak;", "\t\t}", "\t\tx = 1;", "\t} while (0);"], []),
             (["\tdo", "\t{", "\t\tif (x) break;", "\t\twhile (x)", "\t\t{", "\t\t\tx--;", "\t\t}",
               "\t} while (0);"], []),
             (["\tdo", "\t{", "\t\tif (x)", "\t\t{", "\t\t\treturn 0;", "\t\t}", "\t} while (0);"], []),
             (["\tif (x) return 0;", "\tdo", "\t{", "\t\tx = 1;", "\t} while (0);"],
              [("constant_test", "} while (0);")]),
             (["\tdo", "\t{", "\t\tx = 1;", "\t} while (0);"], [("constant_test", "} while (0);")]),
             (["\tdo", "\t{", "\t\tfor (;;)", "\t\t{", "\t\t\tif (x)", "\t\t\t{", "\t\t\t\tbreak;", "\t\t\t}", "\t\t}",
               "\t} while (0);"], [("constant_test", "} while (0);")]),
             (["\tint (*f)() = Bar;", "\treturn f();"], []),
             (["\tif (x)", "\t{", "\t}", "\tif (x) {}", "\twhile (x) ;", "\tfor (x = 0; x < 4; x++)", "\t{}"], []),
             (["\tx = 1;", "\t;"], [("empty_statement", ";")]),
             (["\tif (x)", "\t\tx = 1;", "\telse", "\t{", "\t}"], [("empty_block", "{")]),
             (["\tif (x) x = 1;", "\t{}"], [("empty_block", "{}")])]
    failures = []
    for body, wanted in cases:
        func = [llm.function_line(DEBUG), "int Foo(int *p, int x)", "{", *body, "}"]
        found = fakematch.found(func, 1, IMAGE.__contains__, TREE)
        if found != wanted:
            failures.append(f"/Od: {body} gives {found}, not {wanted}")
    is_debug = fakematch.debug_test(progress.parse_codegen_groups([
        {"start": "0x00401000", "end": "0x00402000", "flags": "/O2 /GS"},
        {"start": "0x00402000", "end": "0x00403000", "flags": "/Od /Ob1 /GS"}]))
    return failures + [f"debug_test gives {not wanted} for 0x{address:08x}, not {wanted}"
                       for address, wanted in {0x00401000: False, 0x00402000: True, 0x00500000: False}.items()
                       if is_debug(address) != wanted]


def check_exe_targets() -> list[str]:
    """A bare number that the exe reads or writes as an address is a raw address, even when the tree declares no
    global there yet, in hex or decimal. A taken address or a register offset is not one: the same number can be a
    flag."""
    rows = [accesses.Access(0x05AB159C, 4, "int", "direct", 0, 1, [ADDRESS]),
            accesses.Access(0x02000000, 0, "int", "address", 1, 0, [ADDRESS]),
            accesses.Access(0x05AB1600, 4, "int", "[reg+]", 1, 0, [ADDRESS])]
    targets = fakematch.direct_targets(rows)
    failures = [] if targets == {0x05AB159C} else [f"direct_targets gives {targets}, not {{0x05ab159c}}"]
    tree = TREE.with_addresses(targets)
    cases = [("return 0x5ab159c;", [("raw_address", "return 0x5ab159c;")]),
             ("return 95098268;", [("raw_address", "return 95098268;")]),
             ("return 0x2000000;", []), ("return 0x5ab1600;", [])]
    for line, wanted in cases:
        found = fakematch.found([llm.function_line(ADDRESS), "int Foo(void)", "{", "\t" + line, "}"], 1,
                                IMAGE.__contains__, tree)
        if found != wanted:
            failures.append(f"{line} gives {found}, not {wanted}")
    return failures


def check_member_path() -> list[str]:
    """The cast form judges the address of a global's member by the member's bytes: one past a float member is a
    neighbor address, a byte inside it is not. A member of a member counts the same."""
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "types.h"
        path.write_text("struct NJS_POINT3 {\n    float x;\n    float y;\n    float z;\n};\n"
                        "static_assert(sizeof(NJS_POINT3) == 0xc);\n\n"
                        "struct OBJ {\n    int id;\n    struct NJS_POINT3 pos;\n};\n"
                        "static_assert(sizeof(OBJ) == 0x10);\n", encoding="utf-8")
        tree = TREE._replace(definitions={"v": "struct NJS_POINT3 v", "o": "struct OBJ o"}, types=names.Types(path))
    cases = {"return *((char *)&v.x + 4);": True, "return *((char *)&v.x + 2);": False,
             "return *((char *)&v + 4);": False, "return *((char *)&o.pos + 0xc);": True,
             "return *((char *)&o.pos.y + 2);": False}
    failures = []
    for line, flagged in cases.items():
        found = fakematch.found([llm.function_line(ADDRESS), "int Foo(void)", "{", "\t" + line, "}"], 1,
                                IMAGE.__contains__, tree)
        wanted = [("neighbor_address", line)] if flagged else []
        if found != wanted:
            failures.append(f"{line} gives {found}, not {wanted}")
    return failures


def check_struct_section() -> list[str]:
    """The Structs section shows a type that a prototype names without the struct keyword, and a typedef's line
    after the lines of the typedefs it names, with the struct it names. A parameter name is no type."""
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "types.h"
        path.write_text("struct NJS_POINT3 {\n    float x;\n};\n\nstruct obj {\n    int id;\n};\n", encoding="utf-8")
        (Path(folder) / "sega.h").write_text("typedef float Float;\ntypedef Float NJS_MATRIX[16];\n"
                                             "typedef struct NJS_POINT3 NJS_VECTOR;\ntypedef void (*HOOK)(int);\n",
                                             encoding="utf-8")
        typedefs = llm.header_typedefs(Path(folder))
        section = llm.struct_section(names.Types(path), "prototype: void Foo(NJS_MATRIX *m, NJS_VECTOR *v, int obj);",
                                     typedefs)
    wanted = ("Structs (a `/* +0xN */` comment is the member's offset):\n```cpp\ntypedef float Float;\n"
              "typedef Float NJS_MATRIX[16];\ntypedef struct NJS_POINT3 NJS_VECTOR;\n\n"
              "struct NJS_POINT3 {\n    float x;\n};\n```\n")
    failures = [f"header_typedefs gives {sorted(typedefs)}"] if sorted(typedefs) != ["Float", "NJS_MATRIX",
                                                                                     "NJS_VECTOR"] else []
    return failures + ([f"struct_section gives {section!r}, not {wanted!r}"] if section != wanted else [])


def check_header_layouts() -> list[str]:
    """The Structs section shows a layout that a hand-written header gives, such as ninja.h's NJS_LINE, also through
    a typedef of it. A generated header holds only what the tables have, so header_types does not read it."""
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "tables.h"
        path.write_text("struct NJS_POINT3 {\n    float x;\n};\n", encoding="utf-8")
        (Path(folder) / "ninja.h").write_text("// ninjastr.h\nstruct NJS_LINE {\n    float px;\n};\n"
                                              "typedef struct NJS_LINE NJS_PLANE;\n", encoding="utf-8")
        (Path(folder) / Path(names.TYPES_H).name).write_text("struct Stale {\n    int a;\n};\n", encoding="utf-8")
        types = llm.header_types(Path(folder), names.Types(path))
        section = llm.struct_section(types, "prototype: void Foo(NJS_PLANE *p);\nlocals: struct NJS_LINE l",
                                     llm.header_typedefs(Path(folder)))
    wanted = ("Structs (a `/* +0xN */` comment is the member's offset):\n```cpp\n"
              "typedef struct NJS_LINE NJS_PLANE;\n\n// ninjastr.h\nstruct NJS_LINE {\n    float px;\n};\n```\n")
    failures = [f"header_types reads {sorted(types.blocks)}"] if sorted(types.blocks) != ["NJS_LINE",
                                                                                          "NJS_POINT3"] else []
    return failures + ([f"struct_section gives {section!r}, not {wanted!r}"] if section != wanted else [])


def check_unlaid_structs() -> list[str]:
    """The Structs section asks once for the layout of each struct that the dossier uses by value when no table,
    header or the file lays it out. A struct that the code only points to needs none."""
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "types.h"
        path.write_text("struct obj {\n    int id;\n};\n", encoding="utf-8")
        types = names.Types(path)
    laid = llm.laid_out(["struct NJS_TEXINFO {\n    void *texaddr;\n};\n", "struct Mine { int x; };\n"])
    facts = ("prototype: void Foo(struct SCORE_TIME t, struct obj o, struct NJS_TEXINFO i, struct Opaque *p);\n"
             "locals: struct CartDispTime c, union Mine m\n  function 0x00401000 void Show(struct SCORE_TIME t);")
    section = llm.struct_section(types, facts, {}, laid)
    wanted = ("No file lays out struct SCORE_TIME. Define it before the function, with members at the offsets that "
              "the code uses.\nNo file lays out struct CartDispTime. Define it before the function, with members at "
              "the offsets that the code uses.\n")
    failures = [f"laid_out gives {sorted(laid)}"] if laid != {"NJS_TEXINFO", "Mine"} else []
    if not section.startswith("Structs (") or not section.endswith("```\n" + wanted):
        failures.append(f"struct_section gives {section!r}, not the obj layout and then {wanted!r}")
    return failures


def check_fold_copies() -> list[str]:
    """fold_copies writes after the includes a copy of another file's static function that a function uses by a name
    several functions share: static, with a comment in place of its annotation. It writes none when the file defines
    the name, when another function of the file has it, or when no tree defines the copy with FUNCTION."""
    target = project.game_config().target
    rows = [("0x00401000", "Caller", "G", "src/a.c"), ("0x00402000", "Fold", "L", "src/b.c"),
            ("0x00402100", "Fold", "L", "src/x.c"), ("0x00403000", "Open", "L", "src/c.c"),
            ("0x00403100", "Open", "L", "src/x.c"), ("0x00404000", "Own", "L", "src/x.c"),
            ("0x00404100", "Own", "L", "src/a.c"), ("0x00405000", "Mine", "L", "src/x.c"),
            ("0x00405100", "Mine", "L", "src/y.c")]
    text = (f'#include "a.h"\n\nstatic void Mine(void)\n{{\n}}\n\n// FUNCTION: {target} 0x00401000\nvoid Caller(void)\n'
            "{\n\tFold(1);\n\tOpen();\n\tOwn();\n\tMine();\n}\n")
    wanted = text.replace("\n\nstatic void Mine", "\n\n// FOLD: the game's link folded this copy into the one of b.c "
                          "(0x00402000).\nstatic void Fold(int x)\n{\n\tx++;\n}\n\nstatic void Mine")
    with tempfile.TemporaryDirectory() as folder:
        root, tables = Path(folder) / "tree", Path(folder) / "tables"
        (root / "src").mkdir(parents=True)
        tables.mkdir()
        table = "address\tname\tscope\tfile\n" + "".join("\t".join(row) + "\n" for row in rows)
        (tables / "functions.tsv").write_text(table, encoding="utf-8")
        (tables / "callers.tsv").write_text("0x00402000\t0x00401000 (ref)\n0x00403000\t0x00401000\n"
                                            "0x00404000\t0x00401000\n0x00405000\t0x00401000\n", encoding="utf-8")
        (root / "src/b.c").write_text(f'#include "b.h"\n\n// FUNCTION: {target} 0x00402000\nvoid Fold(int x)\n'
                                      "{\n\tx++;\n}\n", encoding="utf-8")
        (root / "src/c.c").write_text(f"// STUB: {target} 0x00403000\nstatic void Open(void)\n{{\n}}\n",
                                      encoding="utf-8")
        found = llm.fold_copies(text, "src/a.c", [Path(folder) / "none", root], str(tables))
        again = llm.fold_copies(found, "src/a.c", [root], str(tables))
    failures = [f"fold_copies gives {found!r}, not {wanted!r}"] if found != wanted else []
    return failures + ([f"fold_copies of its own output gives {again!r}"] if again != found else [])


def check_own_stubs() -> list[str]:
    """own_stubs writes a static STUB in address order, with its prototype at the top, of each function of the file
    that a function uses by a name several functions share. It writes none for a name one function has, or when the
    file defines the name."""
    target = project.game_config().target
    rows = [("0x00401000", "Caller", "G", "src/a.c", "void Caller(struct task *tp);"),
            ("0x00400800", "Normal", "L", "src/a.c", "void Normal(struct task *tp);"),
            ("0x00402000", "Normal", "L", "src/b.c", "void Normal(struct task *tp);"),
            ("0x00401800", "Done", "L", "src/a.c", "int Done(void);"),
            ("0x00402100", "Done", "L", "src/b.c", "int Done(void);"),
            ("0x00401900", "Unique", "L", "src/a.c", "void Unique(void);"),
            ("0x00401a00", "Ported", "L", "src/a.c", "void Ported(void);"),
            ("0x00402200", "Ported", "L", "src/b.c", "void Ported(void);")]
    text = (f'#include "a.h"\n\n// FUNCTION: {target} 0x00401000\nvoid Caller(struct task *tp)\n'
            "{\n\ttp->exec = Normal;\n\tUnique();\n\tPorted();\n\tDone();\n}\n\n"
            f"// FUNCTION: {target} 0x00401a00\nstatic void Ported(void)\n{{\n}}\n")
    wanted = (f'#include "a.h"\nstatic int Done(void);\nstatic void Normal(struct task *tp);\n\n'
              f"// STUB: {target} 0x00400800\nstatic void Normal(struct task *tp)\n{{\n}}\n\n"
              f"// FUNCTION: {target} 0x00401000\nvoid Caller(struct task *tp)\n"
              "{\n\ttp->exec = Normal;\n\tUnique();\n\tPorted();\n\tDone();\n}\n\n"
              f"{stubpairs.OFF}\n// STUB: {target} 0x00401800\nstatic int Done(void)\n{{\n\treturn (int)0;\n}}\n"
              f"{stubpairs.ON}\n\n"
              f"// FUNCTION: {target} 0x00401a00\nstatic void Ported(void)\n{{\n}}\n")
    with tempfile.TemporaryDirectory() as folder:
        tables = Path(folder)
        (tables / "functions.tsv").write_text("address\tname\tscope\tfile\tproto\n" + "".join(
            "\t".join(row) + "\n" for row in rows), encoding="utf-8")
        (tables / "callers.tsv").write_text("0x00400800\t0x00401000 (ref)\n0x00401800\t0x00401000\n"
                                            "0x00401900\t0x00401000\n0x00401a00\t0x00401000\n", encoding="utf-8")
        found = llm.own_stubs(text, "src/a.c", str(tables))
        again = llm.own_stubs(found, "src/a.c", str(tables))
    failures = [f"own_stubs gives {found!r}, not {wanted!r}"] if found != wanted else []
    return failures + ([f"own_stubs of its own output gives {again!r}"] if again != found else [])


def check_own_globals() -> list[str]:
    """own_globals writes after the includes a static definition under a GLOBAL annotation of a global that the file
    uses by a name several globals share, when the file's object, of which it is the only file, has one, and drops
    the file's own declaration of it. The definition has that declaration's type, with the row's size when it leaves
    the size out, else the row's, sized from the row's bytes. It writes none for a name one global has, when the
    file defines the name, or when another file has functions of the object."""
    target = project.game_config().target
    functions = [("0x00401000", "Caller", "a.obj", "src/a.c"), ("0x00401100", "Other", "c.obj", "src/c.c"),
                 ("0x00401200", "More", "c.obj", "src/d.c")]
    shared = [("0x00600000", "info", "struct INFO {}[?]", "struct INFO", "?", "24", "a.obj"),
              ("0x00600100", "info", "struct INFO {}[?]", "struct INFO", "?", "8", "b.obj"),
              ("0x00600200", "once", "int {}", "int", "", "4", "a.obj"),
              ("0x00600300", "mine", "int {}", "int", "", "4", "a.obj"),
              ("0x00600400", "mine", "int {}", "int", "", "4", "b.obj"),
              ("0x00600500", "theirs", "int {}", "int", "", "4", "c.obj"),
              ("0x00600600", "theirs", "int {}", "int", "", "4", "b.obj"),
              ("0x00600700", "kept", "const struct INFO {}[?]", "const struct INFO", "?", "8", "a.obj"),
              ("0x00600800", "kept", "const struct INFO {}[?]", "const struct INFO", "?", "8", "b.obj"),
              ("0x00600900", "sized", "struct INFO {}[?]", "struct INFO", "?", "16", "a.obj"),
              ("0x00600a00", "sized", "struct INFO {}[?]", "struct INFO", "?", "8", "b.obj")]
    declarations = "\nextern struct INFO kept;\nextern struct INFO sized[];\n\nstatic int mine"
    text = (f'#include "a.h"{declarations};\n\n// FUNCTION: {target} 0x00401000\n'
            "int Caller(void)\n{\n\treturn info[0].x + kept.x + sized[1].y + once + mine + theirs;\n}\n")
    wanted = text.replace(declarations, f"\n\n// GLOBAL: {target} 0x00600000\nstatic struct INFO info[3];\n\n"
                          f"// GLOBAL: {target} 0x00600700\nstatic struct INFO kept;\n\n"
                          f"// GLOBAL: {target} 0x00600900\nstatic struct INFO sized[2];\n\nstatic int mine")
    with tempfile.TemporaryDirectory() as folder:
        tables = Path(folder)
        (tables / "functions.tsv").write_text("address\tname\tobject\tfile\n" + "".join(
            "\t".join(row) + "\n" for row in functions), encoding="utf-8")
        (tables / "globals.tsv").write_text("address\tname\tdecl\tbase\tdims\tsize\tobject\n" + "".join(
            "\t".join(row) + "\n" for row in shared), encoding="utf-8")
        (tables / "types.h").write_text("struct INFO {\n    int x;\n    int y;\n};\nstatic_assert(sizeof(INFO) == 0x8);"
                                        "\n", encoding="utf-8")
        types = names.Types(tables / "types.h")
        found = llm.own_globals(text, "src/a.c", str(tables), types)
        again = llm.own_globals(found, "src/a.c", str(tables), types)
        other = llm.own_globals(text, "src/c.c", str(tables), types)
    failures = [f"own_globals gives {found!r}, not {wanted!r}"] if found != wanted else []
    failures += [f"own_globals of its own output gives {again!r}"] if again != found else []
    return failures + ([f"own_globals of a file that shares its object gives {other!r}"] if other != text else [])


def check_try_globals() -> list[str]:
    """Tree.with_decls knows the globals that a try declares: a number added to its pointer is an offset, and the
    address of its DAT_ is a raw address. The tree alone knows neither."""
    tree = TREE.with_decls(["extern int *DAT_00600020;", "extern int DAT_00600010;", "void Bar(int);"])
    added = "return (int)((char *)DAT_00600020 + 0x00500000);"
    cases = [(added, tree, []), (added, TREE, [("raw_address", added)]),
             ("return 0x00600010;", tree, [("raw_address", "return 0x00600010;")]), ("return 0x00600010;", TREE, [])]
    failures = []
    for line, known, wanted in cases:
        found = fakematch.found([llm.function_line(ADDRESS), "int Foo(void)", "{", "\t" + line, "}"], 1,
                                IMAGE.__contains__, known)
        if found != wanted:
            failures.append(f"{line} gives {found} {'with' if known is tree else 'without'} the try's globals, "
                            f"not {wanted}")
    return failures


def check_address_test() -> list[str]:
    """fakematch.address_test knows a function's start, and a global's start, each of its bytes and its end. A global
    of size 0, whose size is unknown, counts only at its start. A number of one bit counts only at a start."""
    known = fakematch.address_test({0x00401000}, [(0x00600000, 0x10), (0x00600100, 4), (0x00600200, 0),
                                                  (0x00600204, 4), (0x01fffff0, 0x20), (0x00800000, 4),
                                                  (0x00fffff0, 0x10)])
    cases = {0x00400fff: False, 0x00401000: True, 0x00401001: False, 0x00600000: True, 0x0060000c: True,
             0x00600010: True, 0x00600011: False, 0x00600100: True, 0x00600104: True, 0x00600105: False,
             0x00600200: True, 0x00600201: False, 0x00600204: True, 0x00600208: True, 0x01fffff8: True,
             0x02000000: False, 0x00800000: True, 0x01000000: False}
    return [f"address_test gives {known(address)} for 0x{address:08x}, not {wanted}"
            for address, wanted in cases.items() if known(address) != wanted]


def check_table_test() -> list[str]:
    """fakematch.table_test knows a multiple of 4 in read-only data whose first 4 bytes are a function's start, as a
    vtable's are, and not a number in writable data, a pointer to data, or an address that is not a multiple of 4."""
    class Image:
        words = {0x00a5d858: 0x00414360, 0x00a5d860: 0x00a5d000, 0x01ffd000: 0x00414360}

        def is_read_only_data(self, address):
            return 0x00a00000 <= address < 0x00b00000

        def read(self, address, size):
            return self.words.get(address, 0).to_bytes(4, "little")[:size]

    is_table = fakematch.table_test(Image(), {0x00414360})
    cases = {0x00a5d858: True, 0x00a5d860: False, 0x00a5d85a: False, 0x01ffd000: False, 0x02000000: False}
    return [f"table_test gives {is_table(address)} for 0x{address:08x}, not {wanted}"
            for address, wanted in cases.items() if is_table(address) != wanted]


def check_read_tree() -> list[str]:
    """fakematch.read_tree sizes the globals of a source's GLOBAL annotation, initializer and all, and of the
    definitions that decls wrote, and knows the functions of data/functions.csv."""
    target = project.game_config().target
    first = progress.load_functions()[0]["address"]
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        (root / names.GLOBALS_CPP).parent.mkdir(parents=True)
        (root / "src/a.c").write_text(f"// GLOBAL: {target} 0x00600400\nchar Name[0x10] = {{\n\t1,\n}};\n",
                                      encoding="utf-8")
        (root / names.GLOBALS_CPP).write_text(f"// GLOBAL: {target} 0x00600000\nint DAT_00600000[4];\n",
                                              encoding="utf-8")
        tree = fakematch.read_tree(root)
        cases = {first: True, 0x00600010: True, 0x00600011: False, 0x00600410: True, 0x00600411: False}
        failures = [f"read_tree gives {tree.is_address(address)} for 0x{address:08x}, not {wanted}"
                    for address, wanted in cases.items() if tree.is_address(address) != wanted]
        sizes = {"Name": (0x10, True), "DAT_00600000": (0x10, True), "Other": (0, False)}
        return failures + [f"read_tree gives {name} {tree.size(name)} bytes, pointer {tree.is_pointer(name)}, "
                           f"not {wanted}" for name, wanted in sizes.items()
                           if (tree.size(name), tree.is_pointer(name)) != wanted]


def check_refusal_names() -> list[str]:
    """The refusal of a raw address names the symbol there, and a global that holds it with the offset."""
    symbols = [(0x008a5ce0, "FUN_008a5ce0", None), (0x05cda1d0, "DAT_05cda1d0", 16)]
    cases = [("tp->exec = (void (*)(struct task *))0x8a5ce0;", "0x8a5ce0 is `FUN_008a5ce0`"),
             ("p = (char *)0x5cda1d8;", "0x5cda1d8 is `DAT_05cda1d0 + 0x8`"),
             ("p = (char *)0x5cda1e0;", "use the global or function at that address by its name")]
    failures = []
    for line, wanted in cases:
        note = llm.refusal([("raw_address", line)], lambda a: llm.symbol_at(symbols, a))
        if wanted not in note or (wanted.startswith("use") and " is `" in note):
            failures.append(f"the refusal of {line!r} is {note!r}, without {wanted!r}")
    return failures


def check_constant_globals() -> list[str]:
    """A float or double DAT_ that the reply declares where the exe holds a literal in read-only data is refused, and
    the refusal names the literal. Another type, an array, a named global or an address with no literal is not."""
    literals = {(0x0095cbf8, 4): "0.5f", (0x00956608, 8): "2.0"}

    def literal_at(address, width):
        return literals.get((address, width))

    decls = ["extern float DAT_0095cbf8;", "extern const double DAT_00956608;", "extern int DAT_0095cbf8;",
             "extern float DAT_0095cbf8[2];", "extern float Scale;", "extern float DAT_00a00000;"]
    found = fakematch.constant_globals(decls, literal_at)
    wanted = [("constant_global", "extern float DAT_0095cbf8;"), ("constant_global", "extern const double DAT_00956608;")]
    failures = [] if found == wanted else [f"constant_globals gives {found}, not {wanted}"]
    note = llm.refusal(found[:1], literal_at=literal_at)
    if "write `0.5f` in its place" not in note:
        failures.append(f"the refusal of a constant global is {note!r}, without its literal")
    return failures


def check_debug_constants() -> list[str]:
    """At /Od, a float literal in arithmetic or a comparison compiles to a qword operand, so a float DAT_ that the code
    uses there is a float object, not a literal. A float literal in a plain load is a dword, and a double literal is a
    qword everywhere: those still count."""
    failures = []
    for text, wanted in [("x = y * DAT_0095cbf8;", True), ("x = DAT_0095cbf8 * y;", True),
                         ("x += DAT_0095cbf8;", True), ("if (DAT_0095cbf8 < x)", True),
                         ("x = DAT_0095cbf8 == y;", True), ("x = -DAT_0095cbf8;", True),
                         ("x = y * (float)DAT_0095cbf8;", True), ("x = (DAT_0095cbf8) * y;", True),
                         ("x = DAT_0095cbf8;\ny = z * DAT_0095cbf8;", True), ("x = DAT_0095cbf8;", False),
                         ("return DAT_0095cbf8;", False), ("f(a, DAT_0095cbf8);", False),
                         ("x = f(DAT_0095cbf8) * y;", False), ("x = (float)DAT_0095cbf8;", False),
                         ("x = a ? DAT_0095cbf8 : b;", False), ("x = DAT_0095cbf8; // y * DAT_0095cbf8", False)]:
        if fakematch.in_arithmetic(text, "DAT_0095cbf8") != wanted:
            failures.append(f"in_arithmetic gives {not wanted} for {text!r}")
    literals = {(0x0095cbf8, 4): "0.5f", (0x00956608, 8): "2.0"}
    decls = ["extern const float DAT_0095cbf8;", "extern const double DAT_00956608;"]
    for text, debug, wanted in [("x = DAT_0095cbf8 * DAT_00956608;", True, decls[1:]),
                                ("x = DAT_0095cbf8 * DAT_00956608;", False, decls),
                                ("x = DAT_0095cbf8;\ny = DAT_00956608;", True, decls)]:
        found = [line for _, line in fakematch.constant_globals(decls, lambda *at: literals.get(at), text, debug)]
        if found != wanted:
            failures.append(f"constant_globals gives {found} for {text!r} with debug {debug}, not {wanted}")
    return failures


def check_annotation_below_signature() -> list[str]:
    """A reply with the annotation between the signature and the body parses as if the annotation were above it."""
    below = "\n".join(["```cpp", "int Foo(void)", llm.function_line(ADDRESS), "{", "\treturn 1;", "}", "```"])
    found = llm.parse_reply(below, ADDRESS)
    wanted = ([], [llm.function_line(ADDRESS), "int Foo(void)", "{", "\treturn 1;", "}"])
    return [] if found == wanted else [f"an annotation below the signature gives {found}, not {wanted}"]


def check_struct_in_reply() -> list[str]:
    """A struct that the reply defines over several lines above the function is one declaration, and it lands whole
    after the includes even when the file holds some of its lines. A file that holds it already gets no copy."""
    struct = ["struct SCORE_TIME", "{", "\tint a;", "\tfloat x; // seconds", "};"]
    func = [llm.function_line(ADDRESS), "void Foo(struct SCORE_TIME t)", "{", "\tint a;", "}"]
    reply = "\n".join(["```cpp", *struct, "extern int g;", *func, "```"])
    wanted = (["\n".join(struct), "extern int g;"], func)
    found = llm.parse_reply(reply, ADDRESS)
    if found != wanted:
        return [f"a reply with a struct over several lines gives {found}, not {wanted}"]
    base = '#include "decls.h"\n\nvoid Bar(void)\n{\n\tint a;\n};\n'
    landed = llm.apply_function(base, ADDRESS, *found)
    if not landed.startswith('#include "decls.h"\n' + "\n".join(struct) + "\nextern int g;\n"):
        return [f"the struct does not land whole after the includes:\n{landed}"]
    if llm.with_declarations(landed, found[0]) != landed:
        return ["a file that holds the struct already gets another copy"]
    return []


def check_live() -> list[str]:
    """The live file holds the last try: its header, the reply as the client handed it over, then its result."""
    live = solved(2, never_too_long).live
    wanted = [["content", "no code"], {"result": "had no function in the reply"}]
    if not live or live[0].get("try") != 2 or live[0].get("address") != llm.hexa(ADDRESS) or live[1:] != wanted:
        return [f"the live file of 2 tries is {live}, not try 2's header and then {wanted}"]
    return []


def check_live_ends() -> list[str]:
    """A try that ends without a reply closes the live file too, so the page does not wait for its result."""
    def fails(messages):
        raise llmclient.ServerError("boom", 500)

    ended = []
    with mock.patch.object(llm, "end_live", ended.append):
        solved(1, lambda messages: True)
        try:
            solved(1, fails)
        except llmclient.ServerError:
            pass
    wanted = ["even the first prompt is too long for the server", "the server failed: boom"]
    return [] if ended == wanted else [f"the tries without a reply end the live file with {ended}, not {wanted}"]


def sse(*events) -> list[bytes]:
    """Server-sent events as the lines a response gives: a str is a raw line, a dict is a data line."""
    lines = []
    for event in events:
        lines += [(event if isinstance(event, str) else "data: " + json.dumps(event)).encode("utf-8") + b"\n", b"\n"]
    return lines


def check_stream_events() -> list[str]:
    """events joins a stream's pieces into the answer parse reads, hands each piece to on_text as it comes, and
    turns an error event into a ServerError with its code, so a full context is asked again."""
    def delta(**fields):
        return {"choices": [{"delta": fields, "finish_reason": None}]}

    stream = sse(": a comment", delta(reasoning_content="Hm."), delta(content="```cpp\n"), delta(content="}\n```"),
                 {"choices": [{"delta": {}, "finish_reason": "stop"}]},
                 {"choices": [], "usage": {"prompt_tokens": 7, "completion_tokens": 3}}, "data: [DONE]")
    pieces = []
    reply = llmclient.parse(llmclient.events(stream, lambda kind, text: pieces.append((kind, text)), 60))
    failures = []
    wanted = llmclient.Reply("```cpp\n}\n```", "Hm.", {"prompt_tokens": 7, "completion_tokens": 3}, "stop")
    if reply != wanted:
        failures.append(f"the stream gives {reply}, not {wanted}")
    if pieces != [("reasoning", "Hm."), ("content", "```cpp\n"), ("content", "}\n```")]:
        failures.append(f"on_text got {pieces}")
    full = {"code": 500, "message": "Context size has been exceeded."}
    for case, line in (("an error event", "error: " + json.dumps(full)), ("an error in a data line", {"error": full})):
        try:
            llmclient.events(sse(delta(content="x"), line), None, 60)
            failures.append(f"{case} gives no ServerError")
        except llmclient.ServerError as e:
            if e.status != 500 or llmclient.CONTEXT_FULL not in str(e):
                failures.append(f"{case} gives status {e.status} and {e}")
    try:
        llmclient.events(sse(delta(content="int f(){")), None, 60)
        failures.append("a stream that the server closes before its end gives no ServerError")
    except llmclient.ServerError:
        pass
    return failures


def check_full_context_restart() -> list[str]:
    """chat asks again after a full context or a failed draft, and first hands on_text ("restart", ""), so the live
    file starts again."""
    draft_failed = ('{"error":{"code":500,"message":"got exception: speculative batch index 4 is not inside the current '
                    'sub-batch [0, 4)","type":"server_error"}}')
    failures = []
    for error in (llmclient.CONTEXT_FULL, draft_failed):
        answers = [llmclient.ServerError(f"the server failed during the reply: {error}", 500),
                   {"choices": [{"message": {"content": "x"}, "finish_reason": "stop"}]}]

        def call(config, path, body=None, timeout=None, read=None):
            answer = answers.pop(0)
            if isinstance(answer, Exception):
                raise answer
            return answer

        pieces = []
        with (mock.patch.object(llmclient, "call", call),
              mock.patch.object(llmclient.time, "sleep", lambda seconds: None)):
            reply = llmclient.chat(llmclient.DEFAULTS, [], 0.0, False, None,
                                   lambda kind, text: pieces.append((kind, text)))
        if pieces != [("restart", "")] or reply.text != "x":
            failures.append(f"{error} gives the pieces {pieces} and the reply {reply.text!r}, not a restart and 'x'")
    return failures


def check_shared_context() -> list[str]:
    """With shared_context, a request starts after the requests that waited longer, once its prompt and max_tokens fit
    beside the running ones or none runs. chat waits until then, holds its room while the reply runs and frees it
    after. A request of a process that ended holds nothing."""
    failures = []
    requests = {"a": {"pid": 1, "tokens": 20000, "since": 0, "running": True},
                "b": {"pid": 1, "tokens": 30000, "since": 1, "running": False},
                "c": {"pid": 1, "tokens": 2000, "since": 2, "running": False}}
    if llmclient.may_start(requests, "c", 32768):
        failures.append("c starts before b, which waited longer")
    if llmclient.may_start(requests, "b", 32768):
        failures.append("b starts although 20000 and 30000 do not fit in 32768")
    del requests["a"]
    if not llmclient.may_start(requests, "b", 32768):
        failures.append("b waits although nothing runs")
    if not llmclient.may_start({"d": {"pid": 1, "tokens": 40000, "since": 0, "running": False}}, "d", 32768):
        failures.append("a request bigger than the shared context does not start alone")

    ended = subprocess.Popen([sys.executable, "-c", "pass"])
    ended.wait()
    with tempfile.TemporaryDirectory() as folder:
        ledger = Path(folder) / "ledger.json"
        holder = {"pid": os.getpid(), "tokens": 900, "since": 0, "running": True}
        ledger.write_text(json.dumps({"other": holder, "ended": {**holder, "pid": ended.pid}}), encoding="utf-8")
        held, waits = [], []

        def call(config, path, body=None, timeout=None, read=None):
            if path == "/apply-template":
                return {"prompt": "p"}
            if path == "/tokenize":
                return {"tokens": [0] * 100}
            held.append(json.loads(ledger.read_text(encoding="utf-8")))
            return {"choices": [{"message": {"content": "x"}, "finish_reason": "stop"}]}

        def sleep(seconds):
            waits.append(seconds)
            if len(waits) > 3:
                raise RuntimeError("still waiting")
            with llmclient.ledger(ledger) as noted:
                noted.pop("other", None)

        config = {**llmclient.DEFAULTS, "shared_context": 1000, "max_tokens": 200}
        with (mock.patch.object(llmclient, "call", call), mock.patch.object(llmclient, "ledger_path", lambda c: ledger),
              mock.patch.object(llmclient.time, "sleep", sleep)):
            try:
                llmclient.chat(config, [], 0.0, False, None)
            except RuntimeError as e:
                failures.append(f"chat {e} after the room freed up: does a request of an ended process hold room?")
        mine = [r for noted in held for r in noted.values()]
        if len(waits) != 1 or len(mine) != 1 or mine[0]["tokens"] != 300 or not mine[0]["running"]:
            failures.append(f"chat waits {len(waits)} times (not 1) and holds {mine} during the reply, not 300 tokens")
        if json.loads(ledger.read_text(encoding="utf-8")):
            failures.append(f"chat leaves {ledger.read_text(encoding='utf-8')} in the shared file")
    return failures


def run() -> list[str]:
    """Every check of this module, in order."""
    failures = []
    for check in (check_too_long, check_thinks,
                  check_stop_below, check_feedback_from, check_sent_log, check_fence_prefill, check_try_tokens,
                  check_forbidden_reply, check_tries_flag,
                  check_prefix_feedback, check_recipes, check_twins, check_refuse_fakematch, check_fn_trick,
                  check_fakematch_kinds, check_note_places,
                  check_debug_kinds, check_exe_targets, check_member_path, check_struct_section, check_header_layouts,
                  check_unlaid_structs, check_fold_copies, check_own_stubs, check_own_globals, check_try_globals,
                  check_address_test, check_table_test, check_read_tree, check_refusal_names, check_constant_globals,
                  check_debug_constants, check_annotation_below_signature, check_struct_in_reply, check_live,
                  check_live_ends, check_stream_events, check_full_context_restart, check_shared_context,
                  check_replies):
        failures += check()
    return failures
