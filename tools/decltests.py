"""Tests of the declaration and name repairs in tools/llm.py: the helpers that drop, add, rename or cast a
declaration when the build output flags a name, and the readers of that output.

run() returns the failures as "<helper> gives <found> for <input>, not <wanted>".
"""

import declgen
import llm
import names
import stubpairs

ANN = "// FUNCTION: SADX 0x00401000"


def check_signature_index() -> list[str]:
    """The signature is the first line after the annotation that is not blank and not a `//` comment, also when it
    is indented, and names.parse_annotations reads the same line."""
    cases = [([ANN, "void Foo(void)", "{", "}"], 1),
             ([ANN, "", "// note", "\t// indented note", "   ", "void Foo(void)", "{", "}"], 5),
             ([ANN, "// FUNCTION: SADX 0x00401004", "static void Foo(void)", "{", "}"], 2),
             ([ANN, "// void Bar(void)", "static int Foo(int a)", "{", "// not a signature", "}"], 2)]
    failures = []
    for func, wanted in cases:
        found = names.signature_index(func)
        if found != wanted:
            failures.append(f"signature_index gives {found} for {func}, not {wanted}")
            continue
        read = names.parse_annotations("\n".join(func))[0][2]
        if read != " ".join(func[wanted].split()):
            failures.append(f"parse_annotations reads `{read}` for {func}, not the line at {wanted}")
    return failures


def check_class_annotations() -> list[str]:
    """A method that its class body defines reads with its class, so functions.h leaves it out. A function in a
    namespace or after the class reads as it stands."""
    text = ("namespace Magic\n{\nclass Base;\nclass Pad : public Base // {\n{\npublic:\n\tPad() {}\n"
            "\t// FUNCTION: SADX 0x00401000\n\tvirtual bool IsDown(int code) const { return false; }\n"
            "\t// FUNCTION: SADX 0x00401010\n\tint Count() { return 1; }\n};\n"
            "\t// FUNCTION: SADX 0x00401020\n\tint Count(int a)\n{\n}\n}\n")
    wanted = ["bool Pad::IsDown(int code) const", "int Pad::Count()", "int Count(int a)"]
    found = [sig for _, _, sig in names.parse_annotations(text)]
    return [] if found == wanted else [f"parse_annotations reads {found} in and after a class, not {wanted}"]


def check_without_static() -> list[str]:
    """`static` goes from the signature line only, also when a comment or a blank line sits between the annotation
    and the signature. The result is None when the signature has no `static`, when SHARED is None, or when the
    name is in SHARED. A `static` in the body stays."""
    body = ["{", "    static int count;", "}"]
    cases = [([ANN, "static void Foo(void)", *body], set(), [ANN, "void Foo(void)", *body]),
             ([ANN, "// note", "static void Foo(void)", *body], set(), [ANN, "// note", "void Foo(void)", *body]),
             ([ANN, "", "  // note", "static void Foo(void)", *body], {"Bar"},
              [ANN, "", "  // note", "void Foo(void)", *body]),
             ([ANN, "static   char *Foo(int a)", *body], set(), [ANN, "char *Foo(int a)", *body]),
             ([ANN, "static\tvoid Foo(void)", *body], set(), [ANN, "void Foo(void)", *body]),
             ([ANN, "// static void Bar(void)", "void Foo(void)", *body], set(), None),
             ([ANN, "static_type Foo(void)", *body], set(), None),
             ([ANN, "static void Foo(void)", *body], {"Foo", "Bar"}, None),
             ([ANN, "// note", "static void Foo(void)", *body], {"Foo"}, None),
             ([ANN, "static void Foo(void)", *body], None, None)]
    failures = []
    for func, shared, wanted in cases:
        before = list(func)
        found = llm.without_static(func, shared)
        if found != wanted:
            failures.append(f"without_static gives {found} for {func} and {shared}, not {wanted}")
        if func != before:
            failures.append(f"without_static changes its input {before} to {func}")
    return failures


def check_kept_alive() -> list[str]:
    """A static definition that nothing else in the file names gets a global that holds its address, or with CALLS a
    global function that calls it and passes its own parameters on (a parameter without a name gets one), when its
    name is in SHARED or SHARED is None. Its own body, its file-scope declarations and comments do not count as naming
    it. Any other file stays as it was."""
    keep = "\n\nvoid *llm_keep_00401000 = (void *)Foo;\n"
    call = "\n\nvoid llm_keep_00401000(void)\n{\n\tFoo();\n}\n"
    foo = [ANN, "static void Foo(void)", "{", "}"]
    params = [ANN, "static int Foo(struct task *tp, float m[16], void (*cb)(int), short, void (*)(void), ...)",
              "{", "\treturn 0;", "}"]
    forward = ("\n\nvoid llm_keep_00401000(struct task *tp, float m[16], void (*cb)(int), short forwarded_3, "
               "void (*forwarded_4)(void), ...)\n{\n\tFoo(tp, m, cb, forwarded_3, forwarded_4);\n}\n")
    cases = [(foo, None, False, keep), (foo, {"Foo"}, False, keep), (foo, {"Bar"}, False, ""),
             (foo, None, True, call), (foo, {"Bar"}, True, ""), (params, None, True, forward),
             ([ANN, "void Foo(void)", "{", "}"], None, True, ""),
             (["static void Foo(void);", "// Foo is set up here", *foo], None, False, keep),
             ([ANN, "static void Foo(void)", "{", "    Foo();", "}"], None, True, call),
             ([*foo, "", "// FUNCTION: SADX 0x00401010", "void Bar(void)", "{", "    Foo();", "}"], None, True, ""),
             ([*foo, "", "void (*hook)(void) = Foo;"], None, False, ""),
             (["// FUNCTION: SADX 0x00401010", "static void Bar(void)", "{", "}"], None, True, "")]
    failures = []
    for lines, shared, calls, wanted in cases:
        text = "\n".join(lines) + "\n"
        expected = text.rstrip("\n") + wanted if wanted else text
        found = llm.kept_alive(text, 0x00401000, shared, calls)
        if found != expected:
            failures.append(f"kept_alive gives {found!r} for {text!r}, {shared} and {calls}, not {expected!r}")
    return failures


WRAP_BASE = "\n".join(['#include "x.h"', "", "// FUNCTION: SADX 0x00001000", "void Exec(void)", "{", "}", ""])
WRAPPED = [stubpairs.OFF, stubpairs.ON]
CALLS_BOTH = WRAP_BASE.replace("{\n}", "{\n\tDraw();\n\tDisp();\n}")


def stub_lines(address: int, sig: str) -> list[str]:
    """The lines of a STUB at ADDRESS with the signature SIG."""
    return [f"// STUB: SADX 0x{address:08x}", sig, "{", "}"]


def pragma_lines(text: str) -> list[str]:
    """The #pragma lines of TEXT, in order."""
    return [line for line in text.split("\n") if line.startswith("#pragma")]


def check_wrapped_stubs() -> list[str]:
    """A STUB that apply_function writes sits between pragma optimize off and on when its file calls it, static or
    not, and has no pair when nothing calls it or the file only takes its address. A function replaces it together
    with the pair, a second stub goes above the pair of a later one, and a rewritten stub keeps one pair. A function
    that calls a stub gives it the pair, and one that stops calling it takes the pair away. A constructor's stub has
    one when its file makes the class with `new`. In /Od code no stub has one, and pair_stubs of its own output
    changes nothing. No definition is left unclosed."""
    draw, disp = stub_lines(0x500, "static void Draw(void)"), stub_lines(0x300, "static void Disp(void)")
    one = llm.apply_function(CALLS_BOTH, 0x500, [], draw)
    two = llm.apply_function(one, 0x300, [], disp)
    function = ["// FUNCTION: SADX 0x00000500", "static void Draw(void)", "{", "\tmarker();", "}"]
    rewritten = llm.apply_function(two, 0x500, [], draw)
    uncalled = llm.apply_function(WRAP_BASE, 0x500, [], draw)
    caller = ["// FUNCTION: SADX 0x00001000", "void Exec(void)", "{", "\tDraw();", "}"]
    called = llm.apply_function(uncalled, 0x1000, [], caller)
    address = llm.apply_function(WRAP_BASE.replace("{\n}", "{\n\tsetup(Draw);\n}"), 0x500, [], draw)
    maker = WRAP_BASE.replace("void Exec(void)\n{\n}", "void Exec(void)\n{\n\tnew Item;\n}")
    constructor = llm.apply_function(maker, 0x500, [], stub_lines(0x500, "Item::Item(void)"))
    cases = [("one stub that its file calls", pragma_lines(one), WRAPPED),
             ("a second stub above the first", pragma_lines(two), WRAPPED * 2),
             ("a function over a stub", pragma_lines(llm.apply_function(two, 0x500, [], function)), WRAPPED),
             ("a stub over a stub", pragma_lines(rewritten), WRAPPED * 2),
             ("a static stub that nothing calls", pragma_lines(uncalled), []),
             ("a global stub that nothing calls",
              pragma_lines(llm.apply_function(WRAP_BASE, 0x500, [], stub_lines(0x500, "void Draw(void)"))), []),
             ("a global stub that its file calls",
              pragma_lines(llm.apply_function(CALLS_BOTH, 0x500, [], stub_lines(0x500, "void Draw(void)"))), WRAPPED),
             ("a stub whose address its file takes", pragma_lines(address), []),
             ("a new caller of a stub", pragma_lines(called), WRAPPED),
             ("a caller that stops calling a stub",
              pragma_lines(llm.apply_function(called, 0x1000, [], caller[:3] + caller[4:])), []),
             ("a constructor's stub", pragma_lines(constructor), WRAPPED),
             ("a constructor's stub that only another member's name scopes",
              pragma_lines(stubpairs.pair_stubs(constructor.replace("\tnew Item;", "\tItem::Count = 0;"), None)), []),
             ("a file without functions",
              pragma_lines(stubpairs.pair_stubs(constructor.replace("// FUNCTION", "// STUB"), None)), []),
             ("/Od code", pragma_lines(stubpairs.pair_stubs(two, "/Od /GS")), [])]
    failures = [f"apply_function leaves {found} for {what}, not {wanted}" for what, found, wanted in cases
                if found != wanted]
    if stubpairs.pair_stubs(two, None) != two:
        failures.append(f"pair_stubs changes its own output {two!r}")
    if llm.unclosed_definitions(two.split("\n")):
        failures.append(f"apply_function leaves an unclosed definition in {two!r}")
    return failures


def check_definition_block() -> list[str]:
    """definition_block is a wrapped stub's definition_span plus its pair, and the span of a definition without one."""
    lines = llm.apply_function(CALLS_BOTH, 0x500, [], stub_lines(0x500, "static void Draw(void)")).split("\n")
    failures = []
    block, span = llm.definition_block(lines, 0x500), llm.definition_span(lines, 0x500)
    if block != (span[0] - 1, span[1] + 1):
        failures.append(f"definition_block gives {block} for a wrapped stub, not the span {span} plus its pair")
    plain = WRAP_BASE.split("\n")
    if llm.definition_block(plain, 0x1000) != llm.definition_span(plain, 0x1000):
        failures.append("definition_block widens a definition that has no pair")
    return failures


def check_stub_functions_wrap() -> list[str]:
    """stub_functions wraps the stub of a function that its file calls, static or not, and not the stub of one that
    nothing in its file calls. A call in a comment does not count."""
    failures = []
    stubbed = llm.stub_functions(WRAP_BASE, [0x1000])
    if pragma_lines(stubbed):
        failures.append(f"stub_functions wraps a global stub in {stubbed!r}")
    static = llm.stub_functions(WRAP_BASE.replace("void Exec", "static void Exec"), [0x1000])
    if pragma_lines(static):
        failures.append(f"stub_functions wraps a static stub that nothing calls in {static!r}")
    caller = ["", "// FUNCTION: SADX 0x00002000", "void Run(void)", "{", "\tExec();", "}", ""]
    for kind in ("void Exec", "static void Exec"):
        called = llm.stub_functions(WRAP_BASE.replace("void Exec", kind).rstrip("\n") + "\n" + "\n".join(caller),
                                    [0x1000])
        if pragma_lines(called) != WRAPPED:
            failures.append(f"stub_functions leaves {pragma_lines(called)} for `{kind}` that its file calls, "
                            "not a wrapped stub")
    commented = llm.stub_functions(WRAP_BASE.rstrip("\n") + "\n// Exec() is set up elsewhere\n", [0x1000])
    if pragma_lines(commented):
        failures.append(f"stub_functions wraps a global stub that only a comment names in {commented!r}")
    return failures


def check_stub_functions_keeps_globals() -> list[str]:
    """stub_functions drops the top-of-file declarations that only the stubbed functions used, and keeps a global's
    definition under its GLOBAL annotation and an explicit template instantiation with the type it names: the build
    would lose the variable at that address, or the template's functions."""
    text = "\n".join(['#include "x.h"', "extern int Count;", "struct Item;", "template class std::vector<Item *>;",
                      "// GLOBAL: SADX 0x05b92e20", "struct MSGC *Msg = 0;", "",
                      "// FUNCTION: SADX 0x00001000", "void Exec(void)", "{", "\tCount = 1;", "\tMsg = 0;", "}", ""])
    found = llm.stub_functions(text, [0x1000]).split("\n")
    failures = []
    if "extern int Count;" in found:
        failures.append(f"stub_functions keeps a declaration only the stub used in {found}")
    if "struct MSGC *Msg = 0;" not in found:
        failures.append(f"stub_functions drops a global's definition under its annotation in {found}")
    if "struct Item;" not in found or "template class std::vector<Item *>;" not in found:
        failures.append(f"stub_functions drops an explicit template instantiation or its type in {found}")
    return failures


def check_stub_functions_whole_structs() -> list[str]:
    """stub_functions keeps or drops a struct definition over several lines as a whole: a member line whose name
    nothing else uses stays while the struct stays, and a struct that only the stubbed function used goes."""
    used = ["struct Used", "{", "\tint a;", "\tfloat x;", "};"]
    text = "\n".join(['#include "x.h"', *used, "struct Mine {", "\tint b;", "};", "struct Empty {", "};", "",
                      "// FUNCTION: SADX 0x00001000", "void Exec(void)", "{", "\tstruct Mine m;", "}", "",
                      "// FUNCTION: SADX 0x00002000", "void Draw(struct Used *u)", "{", "}", ""])
    found = llm.stub_functions(text, [0x1000]).split("\n")
    wanted = ['#include "x.h"', *used, ""]
    return [] if found[:len(wanted)] == wanted else [f"stub_functions leaves the top of the file as {found}"]


def check_cast_calls() -> list[str]:
    """Each call to a clashed name goes through a pointer of the type its declaration gives, without `extern`, with
    parameter names dropped. Other names, members, names with a longer name round them, and names not clashed stay.
    The annotation, the comments above the signature and the signature itself stay, also when the function is
    the clashed name. A name that has no declaration stays."""
    body = ["{", "    Foo(a, 2);", "    x = Bar(3) + Foo(1, 2);", "    p->Foo(1); q.Foo(2); MyFoo(3); Foo2(4); Foo;",
            "    Foo (5);", "}"]
    pointer_foo = "((void (*)(int, int))Foo)"
    decls = ["void Foo(int a, int b);", "extern char *Bar(void);", "static int Baz(void);", "int Qux(int);"]
    cases = [([ANN, "static void Run(void)", *body], decls, {"Foo"},
              [ANN, "static void Run(void)", "{", f"    {pointer_foo}(a, 2);", f"    x = Bar(3) + {pointer_foo}(1, 2);",
               f"    p->Foo(1); q.Foo(2); MyFoo(3); Foo2(4); Foo;", f"    {pointer_foo}(5);", "}"]),
             ([ANN, "static void Run(void)", "{", "    x = Bar(3);", "}"], decls, {"Bar"},
              [ANN, "static void Run(void)", "{", "    x = ((char *(*)(void))Bar)(3);", "}"]),
             ([ANN, "static void Run(void)", "{", "    Baz(1); Qux(2); Zed(3);", "}"], decls, {"Baz", "Zed"},
              [ANN, "static void Run(void)", "{", "    Baz(1); Qux(2); Zed(3);", "}"]),
             ([ANN, "static void Run(void)", "{", "    Foo(1, 2); Bar(3);", "}"], decls, set(),
              [ANN, "static void Run(void)", "{", "    Foo(1, 2); Bar(3);", "}"]),
             ([ANN, "// note: Foo(1)", "", "static void Foo(int a, int b)", "{", "    Foo(a, b);", "}"], decls, {"Foo"},
              [ANN, "// note: Foo(1)", "", "static void Foo(int a, int b)", "{", f"    {pointer_foo}(a, b);", "}"])]
    failures = []
    for func, declared, clashed, wanted in cases:
        found = llm.cast_calls(func, declared, clashed)
        if found != wanted:
            failures.append(f"cast_calls gives {found} for {func} and {sorted(clashed)}, not {wanted}")
    return failures


def check_one_edit_apart() -> list[str]:
    """Two strings are one edit apart when they are equal or differ by one character changed, added or left out,
    at the start, in the middle or at the end. Two changes, a swap of two different characters and a length
    difference of two are not one edit."""
    cases = [("00501000", "00501000", True), ("", "", True), ("", "a", True), ("a", "", True), ("", "ab", False),
             ("00501000", "00501001", True), ("00501000", "10501000", True), ("00501000", "00501011", False),
             ("0050100", "00501000", True), ("00501000", "0050100", True), ("0501000", "00501000", True),
             ("0050100", "00510000", False), ("0501000", "0050100", False), ("ab", "ba", False),
             ("00501000", "005010", False), ("00501000", "0501", False)]
    return [f"one_edit_apart gives {found} for {a!r} and {b!r}, not {wanted}"
            for a, b, wanted in cases if (found := llm.one_edit_apart(a, b)) != wanted]


def check_short_globals() -> list[str]:
    """A flagged DAT_ name with fewer than 8 digits maps to the DAT_ name of an address in the prompt: its digits with
    zeros in front, else the only address one edit apart. The prompt names addresses as DAT_ names or as 0x
    numbers of 6 to 8 digits. No fix for two near addresses, for no address, for a name with 8 digits or for a
    name that is not a DAT_ name. The padded address wins over a near one."""
    prompt = "uses DAT_00501000 and DAT_00501001, mov eax, [0x00502010], call 0x4010"
    cases = [(["DAT_501000"], prompt, {"DAT_501000": "DAT_00501000"}),
             (["DAT_0050201"], prompt, {"DAT_0050201": "DAT_00502010"}),
             (["DAT_0501000"], prompt, {"DAT_0501000": "DAT_00501000"}),
             (["DAT_0050100"], prompt, {}),
             (["DAT_00501000"], prompt, {}),
             (["DAT_99999"], prompt, {}),
             (["FUN_501000", "Foo", "DAT_"], prompt, {}),
             (["DAT_501000"], "", {}),
             (["DAT_502010", "DAT_50100"], "x 0x502010 y 0x00502010 DAT_00501000", {"DAT_502010": "DAT_00502010"}),
             ([], prompt, {})]
    failures = []
    for flagged, text, wanted in cases:
        found = llm.short_globals(flagged, text)
        if found != wanted:
            failures.append(f"short_globals gives {found} for {flagged} and {text!r}, not {wanted}")
    return failures


def check_ftol_casts() -> list[str]:
    """Each call of a float to int helper, in any of its five names and with a space before the bracket, becomes
    `((long)(x))`. Brackets inside the argument stay balanced. A call that is not closed on the line, and
    every call after it, stays as it is. A line without a call, a name that only ends in a helper's name and a
    member of that name stay."""
    cases = [("x = _ftol2_sse(a[i] * (b + c)) + _ftol2_sse(d);", "x = ((long)(a[i] * (b + c))) + ((long)(d));"),
             ("_ftol2_sse(a) + _ftol2(b) + __ftol2_sse(c) + __ftol2(d) + _ftol(e)",
              "((long)(a)) + ((long)(b)) + ((long)(c)) + ((long)(d)) + ((long)(e))"),
             ("return _ftol2_sse (a * 2.0f);", "return ((long)(a * 2.0f));"),
             ("x = _ftol2_sse(a +", "x = _ftol2_sse(a +"),
             ("x = _ftol2_sse(a * (b", "x = _ftol2_sse(a * (b"),
             ("_ftol2_sse(a) + _ftol2_sse(b *", "((long)(a)) + _ftol2_sse(b *"),
             ("_ftol2_sse(a * (b +", "_ftol2_sse(a * (b +"),
             ("my_ftol(a); s._ftol(a); p->_ftol(a); _ftol2_sse_x(a); y = _ftol2_sse;",
              "my_ftol(a); s._ftol(a); p->_ftol(a); _ftol2_sse_x(a); y = _ftol2_sse;"),
             ("x = a + b;", "x = a + b;"),
             ("", "")]
    return [f"ftol_casts gives {found!r} for {line!r}, not {wanted!r}"
            for line, wanted in cases if (found := llm.ftol_casts(line)) != wanted]


def check_with_renames_names() -> list[str]:
    """The names that the build output flags are written another way in the declarations and the function: a global
    with digits missing (flagged as undeclared or as an unresolved variable), the name that decls says to use,
    a runtime function under another name and a Ghidra type. Only names that the code uses change, a name that
    is not flagged stays, and a member of that name stays. The renames come back as old: new. The declarations
    that read the same afterwards are one. Without a rename the inputs come back as they are."""
    prompt = "DAT_00501000 and 0x00502010 in the dossier"
    decls = ["extern int DAT_501000;", "extern int DAT_00501000;", "extern int DAT_0050201;", "unsigned short Flag;"]
    func = [ANN, "static void Run(void)", "{", "    DAT_501000 = DAT_0050201 + sqrtf(x) + p->uint + s.sqrtf;",
            "    uint v = ushort_x + ushort;", "    MyFUN_00401000(1); FUN_00401000(FUN_00401000x);", "}"]
    text = "\n".join(["a.c(4) : error C2065: 'DAT_501000' : undeclared identifier",
                      'b.obj : error LNK2001: unresolved external symbol "int DAT_0050201" (?DAT_0050201@@3HA)',
                      "a.c(5) : error C3861: 'sqrtf': identifier not found",
                      "a.c(6) : error C2065: 'uint' : undeclared identifier",
                      "a.c(7) : error C2065: 'unflagged_name' : undeclared identifier",
                      "decls: FUN_00401000 has the name Foo: use that",
                      "decls: FUN_00403000 has the name Bar: use that"])
    wanted_renames = {"DAT_501000": "DAT_00501000", "DAT_0050201": "DAT_00502010", "sqrtf": "sqrt",
                      "uint": "unsigned int", "FUN_00401000": "Foo"}
    wanted_decls = ["extern int DAT_00501000;", "extern int DAT_00502010;", "unsigned short Flag;"]
    wanted_func = [ANN, "static void Run(void)", "{", "    DAT_00501000 = DAT_00502010 + sqrt(x) + p->uint + s.sqrtf;",
                   "    unsigned int v = ushort_x + ushort;", "    MyFUN_00401000(1); Foo(FUN_00401000x);", "}"]
    cases = [(decls, func, text, prompt, (wanted_decls, wanted_func, wanted_renames)),
             (["void sqrtf(int);"], ["sqrtf(1); _CIsin(2); __builtin_memcpy(3); memset(4);"],
              "error C3861: 'sqrtf': x\nerror C3861: '_CIsin': x\nerror C3861: '__builtin_memcpy': x",
              "", (["void sqrt(int);"], ["sqrt(1); sin(2); memcpy(3); memset(4);"],
                   {"sqrtf": "sqrt", "_CIsin": "sin", "__builtin_memcpy": "memcpy"})),
             (["extern int A;", "extern int A;"], ["use A;"], "", prompt,
              (["extern int A;", "extern int A;"], ["use A;"], {})),
             (["extern int A;"], ["use A;"], "error C3861: 'sqrtf': x\nerror C2065: 'DAT_501000': x\n"
              "decls: FUN_00401000 has the name Foo: use that", prompt, (["extern int A;"], ["use A;"], {})),
             (["extern int A;"], ["use DAT_501000;"], "error C2065: 'DAT_501000': x", "no address here",
              (["extern int A;"], ["use DAT_501000;"], {}))]
    failures = []
    for declared, body, build, text_prompt, wanted in cases:
        found = llm.with_renames(declared, body, build, text_prompt)
        if found != wanted:
            failures.append(f"with_renames gives {found} for {declared}, {body}, {build!r}, not {wanted}")
    return failures


def check_with_renames_order() -> list[str]:
    """The renames of one kind come back in name order, whatever the hash seed: their order is in the feedback that
    the model sees, so a seeded prompt must not change between runs."""
    text = "error C3861: 'sqrtf': x\nerror C3861: '_CIsin': x\nerror C3861: '__builtin_memcpy': x"
    found = list(llm.with_renames([], ["sqrtf(1); _CIsin(2); __builtin_memcpy(3);"], text, "")[2])
    return [] if found == sorted(found) else [f"with_renames gives the renames in the order {found}"]


def check_with_renames_ftol() -> list[str]:
    """A float to int helper that the build flags and the code uses loses its declaration, and the function calls
    become casts, with the renames of the same try: the renames list it as `(long)`. A helper that the build
    does not flag, or that neither the declarations nor the function use, changes nothing."""
    decls = ["int _ftol2_sse(float x);", "extern int DAT_00501000;", "float sqrtf(float);"]
    head, tail = [ANN, "static void Run(void)", "{"], ["    z = sqrtf(f);", "}"]
    calls = [*head, "    y = _ftol2_sse(a * (b + c)) + _ftol2_sse(d);", *tail]
    casts = [*head, "    y = ((long)(a * (b + c))) + ((long)(d));", *tail]
    no_calls = [*head, "    y = a + d;", *tail]
    flagged_two = "error C3861: '_ftol2_sse': x\nerror C3861: 'sqrtf': x"
    cases = [(decls, calls, "error C3861: '_ftol2_sse': identifier not found",
              (["extern int DAT_00501000;", "float sqrtf(float);"], casts, {"_ftol2_sse": "(long)"})),
             (decls, calls, flagged_two,
              (["extern int DAT_00501000;", "float sqrt(float);"], [*casts[:-2], "    z = sqrt(f);", "}"],
               {"sqrtf": "sqrt", "_ftol2_sse": "(long)"})),
             (decls, calls, "error C3861: '_ftol2': x\nerror C3861: '__ftol2': x",
              (decls, calls, {})),
             (decls[1:], no_calls, "error C3861: '_ftol2_sse': x", (decls[1:], no_calls, {})),
             (decls, calls, "a.c(2) : error C2065: 'e' : undeclared identifier", (decls, calls, {}))]
    failures = []
    for declared, body, build, wanted in cases:
        found = llm.with_renames(declared, body, build, "")
        if found != wanted:
            failures.append(f"with_renames gives {found} for {build!r}, not {wanted}")
    return failures


def check_cast_globals() -> list[str]:
    """Each use of a dropped variable goes through a pointer of the type its extern declaration gives, such as
    `(*(int (*)[4])&v)`. The names that changed come back sorted. A member of that name, a longer name, a call
    of the name, the annotation, the comments above the signature and the signature stay, and so does a dropped
    name that has no declaration or no use. The input lines do not change."""
    decls = ["extern unsigned long DAT_00501000;", "extern int Tab[4];", "extern unsigned char *Ptr;", "void Foo(int);"]
    func = [ANN, "// reads DAT_00501000", "static void Run(void)", "{",
            "    a = DAT_00501000 + Tab[1] + *Ptr; Tab[2] = DAT_00501000;",
            "    p->DAT_00501000 = s.Tab; DAT_00501000x = Tab2; DAT_00501000(1);", "}"]
    wanted_func = [ANN, "// reads DAT_00501000", "static void Run(void)", "{",
                   "    a = (*(unsigned long (*))&DAT_00501000) + (*(int (*)[4])&Tab)[1]"
                   " + *(*(unsigned char *(*))&Ptr); (*(int (*)[4])&Tab)[2] = (*(unsigned long (*))&DAT_00501000);",
                   "    p->DAT_00501000 = s.Tab; DAT_00501000x = Tab2; DAT_00501000(1);", "}"]
    every = {"Tab", "DAT_00501000", "Ptr", "Unused", "Foo"}
    cases = [(func, decls, every, (wanted_func, ["DAT_00501000", "Ptr", "Tab"])),
             (func, decls, ["Tab"], ([*func[:4], func[4].replace("Tab[1]", "(*(int (*)[4])&Tab)[1]")
                                      .replace("Tab[2]", "(*(int (*)[4])&Tab)[2]"), func[5], func[6]], ["Tab"])),
             (func, decls, set(), (func, [])),
             (func, [], {"Tab"}, (func, [])),
             ([ANN, "static void Run(void)", "{", "    Foo(Tab);", "}"], decls, {"Foo", "Unused"},
              ([ANN, "static void Run(void)", "{", "    Foo(Tab);", "}"], []))]
    failures = []
    for lines, declared, dropped, wanted in cases:
        before = list(lines)
        found = llm.cast_globals(lines, declared, dropped)
        if found != wanted:
            failures.append(f"cast_globals gives {found} for {lines} and {sorted(dropped)}, not {wanted}")
        if lines != before:
            failures.append(f"cast_globals changes its input {before} to {lines}")
    return failures


def check_runtime_line() -> list[str]:
    """A macro or a function that takes a FILE is declared by its header include. Any other runtime function is
    declared by its C prototype with C linkage."""
    cases = [("va_start", "#include <stdarg.h>"), ("va_end", "#include <stdarg.h>"), ("fopen", "#include <stdio.h>"),
             ("memset", 'extern "C" void *memset(void *dst, int value, unsigned int size);'),
             ("strlen", 'extern "C" unsigned int strlen(const char *s);'),
             ("printf", 'extern "C" int printf(const char *format, ...);')]
    return [f"runtime_line gives {found!r} for {name}, not {wanted!r}"
            for name, wanted in cases if (found := llm.runtime_line(name)) != wanted]


def check_undeclared() -> list[str]:
    """The names with no declaration are the quoted names of errors C3861 and C2065, and the function names of an
    unresolved external symbol that the linker prints in C++ form. A variable that is unresolved, any other
    error and a text without errors name nothing. A name that comes twice is one."""
    cases = [("a.c(5) : error C3861: 'Foo': identifier not found", {"Foo"}),
             ("a.c(5) : error C2065: 'bar' : undeclared identifier", {"bar"}),
             ('a.obj : error LNK2019: unresolved external symbol "void * __cdecl memset(void *,int,unsigned int)" '
              "(?memset@@YAPAXPAXHI@Z) referenced in function Run", {"memset"}),
             ('a.obj : error LNK2019: unresolved external symbol "int DAT_0050201" (?DAT_0050201@@3HA)', set()),
             ("a.c(5) : error C2440: 'Foo': cannot convert from 'int' to 'char'", set()),
             ("a.c(5) : warning C3861: 'Foo': x\n", set()),
             ("a.c(1) : error C3861: 'Foo': x\na.c(2) : error C3861: 'Foo': x\na.c(3) : error C2065: 'Bar': x",
              {"Foo", "Bar"}),
             ("", set())]
    return [f"undeclared gives {found} for {text!r}, not {wanted}"
            for text, wanted in cases if (found := llm.undeclared(text)) != wanted]


def check_with_runtime() -> list[str]:
    """Each runtime function that the build flags as undeclared gets its declaration after the model's, and the model's
    own declarations of it go. The added lines are sorted and each is once. A flagged name that is not a runtime
    function changes nothing: (DECLS, [])."""
    memset = 'extern "C" void *memset(void *dst, int value, unsigned int size);'
    strlen = 'extern "C" unsigned int strlen(const char *s);'
    decls = ["void *memset(void *p, int v, int n);", "void Bar(int);", "extern int strlen_count;",
             "int strlen(const char *s);", "void va_start(int);"]
    one = "a.c(1) : error C3861: 'memset': identifier not found"
    many = "\n".join(["error C3861: 'strlen': x", "error C3861: 'va_start': x", "error C3861: 'va_end': x",
                      "error C3861: 'memset': x", "error C3861: 'memset': x", "error C3861: 'Bar': x"])
    cases = [(decls, one, (["void Bar(int);", "extern int strlen_count;", "int strlen(const char *s);",
                            "void va_start(int);", memset], [memset])),
             (decls, many, (["void Bar(int);", "extern int strlen_count;", "#include <stdarg.h>", strlen, memset],
                            ["#include <stdarg.h>", strlen, memset])),
             (decls, 'error LNK2019: unresolved external symbol "int __cdecl strlen(char const *)" (?strlen@@YAHPBD@Z)',
              (["void *memset(void *p, int v, int n);", "void Bar(int);", "extern int strlen_count;",
                "void va_start(int);", strlen], [strlen])),
             (decls, "error C3861: 'Bar': x\nerror C3861: 'Unknown': x", (decls, [])),
             (decls, "", (decls, [])),
             ([], one, ([memset], [memset]))]
    failures = []
    for declared, text, wanted in cases:
        before = list(declared)
        found = llm.with_runtime(declared, text)
        if found != wanted:
            failures.append(f"with_runtime gives {found} for {text!r} and {before}, not {wanted}")
        if declared != before:
            failures.append(f"with_runtime changes its input {before} to {declared}")
    return failures


def check_with_earlier() -> list[str]:
    """Each name that the build flags as undeclared and that an earlier try declared, but the declarations now do not,
    gets the earlier try's line, after the others. The added lines are sorted by text and each is once. A name
    that is declared, not flagged or not in the earlier try adds nothing: (DECLS, [])."""
    decls = ["void Bar(int);", "extern int Zed;"]
    earlier = {"Foo": "int Foo(void);", "Bar": "void Bar(int, int);", "Zed": "extern int Zed;",
               "Alpha": "extern int Alpha;", "Never": "extern int Never;"}
    text = "\n".join(["error C3861: 'Foo': x", "error C3861: 'Bar': x", "error C2065: 'Zed': x",
                      "error C3861: 'Baz': x"])
    both = "error C3861: 'Foo': x\nerror C2065: 'Alpha': x\nerror C3861: 'Foo': x"
    cases = [(decls, text, (decls + ["int Foo(void);"], ["int Foo(void);"])),
             (decls, both, (decls + ["extern int Alpha;", "int Foo(void);"], ["extern int Alpha;", "int Foo(void);"])),
             (decls, "error C3861: 'Bar': x\nerror C2065: 'Baz': x", (decls, [])),
             (decls, "", (decls, [])),
             ([], "error C2065: 'Never': x", (["extern int Never;"], ["extern int Never;"])),
             (["int Foo(void);", "void Bar(int);"], "error C3861: 'Foo': x",
              (["int Foo(void);", "void Bar(int);"], []))]
    failures = []
    for declared, build, wanted in cases:
        before = list(declared)
        found = llm.with_earlier(declared, build, earlier)
        if found != wanted:
            failures.append(f"with_earlier gives {found} for {build!r} and {before}, not {wanted}")
        if declared != before:
            failures.append(f"with_earlier changes its input {before} to {declared}")
    return failures


def check_without_declarations() -> list[str]:
    """The lines that declare a dropped name go, a function or a variable, with or without `extern` and a comment
    after it. Every other line stays, in its order: the lines of a declaration over two lines, comments, a
    `static` function and the declarations of other names, also when their name only starts with a dropped one."""
    decls = ["void Foo(int a);", "extern int Bar; // note", "extern int Foo2[4];", "static int Baz(void);",
             "// Foo(int)", "void Qux(void *a,", "    int b);", "char *Zed(void);"]
    cases = [({"Foo"}, ["extern int Bar; // note", "extern int Foo2[4];", "static int Baz(void);", "// Foo(int)",
                        "void Qux(void *a,", "    int b);", "char *Zed(void);"]),
             ({"Bar", "Zed", "Absent"}, ["void Foo(int a);", "extern int Foo2[4];", "static int Baz(void);",
                                         "// Foo(int)", "void Qux(void *a,", "    int b);"]),
             ({"Foo2": ["int Foo2[4]"]}, ["void Foo(int a);", "extern int Bar; // note", "static int Baz(void);",
                                          "// Foo(int)", "void Qux(void *a,", "    int b);", "char *Zed(void);"]),
             ({"Baz", "Qux", "b"}, decls),
             (set(), decls)]
    failures = []
    for dropped, wanted in cases:
        found = llm.without_declarations(decls, dropped)
        if found != wanted:
            failures.append(f"without_declarations gives {found} for {sorted(dropped)}, not {wanted}")
    if llm.without_declarations([], {"Foo"}) != []:
        failures.append("without_declarations gives lines for no lines")
    return failures


def check_tool_lines() -> list[str]:
    """The tool output keeps every line except the decls lines that are a summary (they hold "functions (") and the
    decls lines in KNOWN. A line that only holds "functions (" or equals a known line without the decls prefix
    stays."""
    known = {"decls: Foo: old warning"}
    text = "\n".join(["decls: 12 functions (3 stubs)", "decls: Foo: old warning", "decls: Foo: new warning",
                      "functions (not a decls line)", "Foo: old warning", "a.c(1) : error C2065: 'x' : x", ""])
    cases = [(text, known, ["decls: Foo: new warning", "functions (not a decls line)", "Foo: old warning",
                            "a.c(1) : error C2065: 'x' : x"]),
             (text, set(), ["decls: Foo: old warning", "decls: Foo: new warning", "functions (not a decls line)",
                            "Foo: old warning", "a.c(1) : error C2065: 'x' : x"]),
             ("one\r\ntwo\r\n", known, ["one", "two"]),
             ("", known, [])]
    return [f"tool_lines gives {found} for {text!r} and {sorted(kn)}, not {wanted}"
            for text, kn, wanted in cases if (found := llm.tool_lines(text, kn)) != wanted]


def check_about_reply() -> list[str]:
    """The build output keeps every line that is not a decls line, and the decls lines that name a word of the
    reply's code. A decls line that shares only a C keyword or type, a number or a comment's word with the reply
    goes: it is about the tree."""
    decls = ["extern int Count;"]
    func = ["// FUNCTION: SADX 0x00001000", "void Exec(void)", "{", "\tCount = FUN_00402000(4); // the name", "}"]
    text = "\n".join(["decls: Count: sources declare it in 2 ways: int, short",
                      "decls: FUN_00402000 has the name memset: use that",
                      "decls: DAT_00500000: inside DAT_00500100 (0x00500100, int[4]) at +4. Remove that declaration",
                      "decls: Other has the name Thing: use that",
                      "a.c(1) : error C2065: 'x' : undeclared"])
    wanted = ["decls: Count: sources declare it in 2 ways: int, short",
              "decls: FUN_00402000 has the name memset: use that",
              "a.c(1) : error C2065: 'x' : undeclared"]
    found = llm.about_reply(text, decls, func).split("\n")
    return [] if found == wanted else [f"about_reply gives {found}, not {wanted}"]


def check_build_errors() -> list[str]:
    """The lines that say why the build failed are the error lines, the fatal lines and the decls lines that are not
    summaries or known, in order, at most ERROR_LINES of them. Without such a line the last ERROR_LINES lines
    come back. When a line says the build holds no code for the function, the hint about `static` ends the list,
    after the cap. Object file names lose their .obj."""
    cap = llm.ERROR_LINES
    hint = ("If the function is `static`, drop the `static`: the compiler leaves out a static function "
            "that nothing in the build calls, so there is nothing to score.")
    known = {"decls: old"}
    many_errors = [f"a.c({i}) : error C2065: 'x{i}' : x" for i in range(cap + 1)]
    plain = [f"line {i}" for i in range(cap + 10)]
    cases = [("note\na.c(1) : error C2065: 'x' : x\nwarning\nLINK : fatal error LNK1120: 1 unresolved\n"
              "decls: new\ndecls: old\ndecls: 9 functions (1 stubs)\n", ["a.c(1) : error C2065: 'x' : x",
                                                                        "LINK : fatal error LNK1120: 1 unresolved",
                                                                        "decls: new"]),
             ("fatal: no such thing\nplain", ["fatal: no such thing"]),
             ("\n".join(many_errors), many_errors[:cap]),
             ("\n".join(plain), plain[-cap:]),
             ("one\ntwo", ["one", "two"]),
             ("", []),
             (f"a.c(1) : error C2065: 'x' : x\nsomething\n{llm.NOT_BUILT}: Run",
              ["a.c(1) : error C2065: 'x' : x", hint]),
             (f"note\n{llm.NOT_BUILT}: Run", ["note", f"{llm.NOT_BUILT}: Run", hint]),
             ("\n".join(many_errors) + f"\n{llm.NOT_BUILT}", many_errors[:cap] + [hint]),
             ("decls: old\ndecls: 4 functions (0 stubs)\nnote", ["note"]),
             ('a.c.obj : error LNK2005: "x" already defined in b.cpp.obj',
              ['a.c : error LNK2005: "x" already defined in b.cpp'])]
    return [f"build_errors gives {found} for {text!r}, not {wanted}"
            for text, wanted in cases if (found := llm.build_errors(text, known)) != wanted]


def check_error_count() -> list[str]:
    """Each line with " error " counts as a compiler error, a fatal error too. Warnings, other lines and known decls
    lines do not count, nor does a decls summary line. An empty text has none."""
    known = {"decls: old error line"}
    cases = [("a.c(1) : error C2065: 'x' : x\nb.c(2) : error C2143: y\nc.c(3) : warning C4244: z", 2),
             ("LINK : fatal error LNK1120: 1 unresolved externals", 1),
             ("decls: old error line\ndecls: 3 functions (0 stubs)\nno problem here\nan error-free line", 0),
             ("a.c(1) : error C2065: 'x' : x\na.c(1) : error C2065: 'x' : x", 2),
             ("", 0)]
    return [f"error_count gives {found} for {text!r}, not {wanted}"
            for text, wanted in cases if (found := llm.error_count(text, known)) != wanted]


def check_own_types() -> list[str]:
    """own_types reads the types that a file defines at file scope: not one it only declares or uses, nor one in a
    comment or inside a function."""
    text = ("struct Work\n{\n\tint x;\n};\nunion U { int i; };\nenum MODE : int { A };\nclass Ctrl\n{\n};\n"
            "struct Other;\n"
            "// struct Note {\nstruct Used *Foo(struct Used *p)\n{\n\tstruct Inner { int y; } a;\n}\n")
    found, wanted = declgen.own_types(text), {"Work", "U", "MODE", "Ctrl"}
    return [] if found == wanted else [f"own_types gives {sorted(found)}, not {sorted(wanted)}"]


def check_static_variables() -> list[str]:
    """static_variables reads the static variables of a file at file scope: not a static function, a static local, an
    extern variable or a name in a comment."""
    text = ("static long GameLoop;\nstatic struct Work *Works[4][2];\nstatic const int Table[] = {1, 2};\n"
            "extern int Far;\n"
            "// static int Note;\nstatic void Foo(int a);\nstatic int Bar(void)\n{\n"
            "\tstatic int count;\n\treturn count;\n}\n")
    found, wanted = names.static_variables(text), {"GameLoop", "Works", "Table"}
    return [] if found == wanted else [f"static_variables gives {sorted(found)}, not {sorted(wanted)}"]


def check_file_variables() -> list[str]:
    """file_variables adds the `extern` lines and the GLOBAL definitions of a file to its static variables: not a
    function, a local or a name in a comment."""
    text = ("extern struct Lamp lamp;\nstatic int Count;\n// extern int Note;\nextern int Bar(void);\n"
            "extern void Fill(float (*rows)[4]);\nextern void (*Hook)(int);\n\n"
            "// GLOBAL: SADX 0x00000010\nstruct Lamp sun = {1};\n\nvoid Foo(int a)\n{\n\tint local;\n}\n")
    found, wanted = names.file_variables(text), {"lamp", "Count", "sun", "Hook"}
    return [] if found == wanted else [f"file_variables gives {sorted(found)}, not {sorted(wanted)}"]


def check_name_line() -> list[str]:
    """Only a pointer to an array needs its name in a comment for reccmp."""
    cases = {"struct Point (*Lines)[20][2]": ["// Lines"], "struct Point Lines[20][2]": [], "void (*Hook)(int)": [],
             "int (*Hooks[4])(int)": []}
    return [f"name_line gives {found} for {definition!r}, not {wanted}"
            for definition, wanted in cases.items() if (found := declgen.name_line(definition)) != wanted]


def check_names_only() -> list[str]:
    """A diff whose changed lines differ only in reccmp's names is names only. A moved line is not, though both
    sides hold it, and neither is a diff with no changed lines."""
    renamed = ("0x5aa7e8 : -call njSqrt (FUNCTION)\n"
               "         : +call FUN_00788f30 (FUNCTION) \t(npc_sonic.c:174)\n")
    moved = ("         : +push ecx \t(npc_sonic.c:174)\n"
             "0x5aa7e1 : fld dword ptr [ebp - 0xc]\n"
             "0x5aa7e4 : -push ecx\n")
    cases = [(renamed, True), (moved, False), (renamed + moved, False),
             ("0x5aa7e1 : fld dword ptr [ebp - 0xc]\n", False)]
    return [f"names_only gives {found} for {diff!r}, not {wanted}"
            for diff, wanted in cases if (found := llm.names_only(diff)) != wanted]


def run() -> list[str]:
    """Every check of this module, in order."""
    checks = [check_signature_index, check_class_annotations, check_without_static, check_kept_alive,
              check_wrapped_stubs, check_definition_block, check_name_line, check_stub_functions_wrap,
              check_stub_functions_keeps_globals, check_stub_functions_whole_structs, check_cast_calls,
              check_one_edit_apart, check_short_globals, check_ftol_casts, check_with_renames_names,
              check_with_renames_order, check_with_renames_ftol, check_cast_globals, check_runtime_line,
              check_undeclared, check_with_runtime, check_with_earlier, check_without_declarations, check_tool_lines,
              check_about_reply, check_build_errors, check_error_count, check_own_types, check_static_variables,
              check_file_variables, check_names_only]
    return [failure for check in checks for failure in check()]
