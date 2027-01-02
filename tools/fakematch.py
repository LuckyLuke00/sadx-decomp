"""The lines of a function definition that are not the plain C a programmer writes, though they can build the same
code: a fake match.

The kinds:
  raw_address      a cast applied to an address in the exe, such as *(T *)0x5edd884 or *(T *)(i * 4 + 0x5edd884), an
                   address in the exe plus a scaled index, such as 0x5baf6a0 + i * 0xc, or a bare number that is the
                   address of a function or a global the tree knows, or of a table of functions in read-only data,
                   such as a vtable. A number added to a pointer is an offset.
                   A number of one bit, such as 0x2000000, inside a global or at its end is a flag.
  index_game       an index then an offset, such as *(&p[1] - 1)
  neighbor_address a variable's address moved by a number, such as *(&p + 1) or (&p)[1], or a tree global's address
                   cast and moved out of its bytes, such as (char *)&p + i * 4 with p an int: it reaches what the build
                   stores next to the variable. A move inside the bytes, such as (char *)&p + 2, reads a part of p.
                   Also the last element of a tree global's array, or one past it, with an index added, such as
                   &p[3] + i with p an int [4]: the index walks what comes after p
  foreign_step     a tree global's array walked in steps that are longer than its elements and no number of them, such
                   as (char *)p + i * 0x3c with elements of 0x30 bytes: the steps are those of another array, so the
                   source named that one and p only holds the address
  address_pun      a variable read through a pointer of another type, such as *(int *)&x, *(int *)(void *)&x or
                   reinterpret_cast<int *>(&x). Also a tree global's array read so at a number, such as
                   *(float *)(p + 12) with p a char []: p is a struct, or p + 12 is another variable
  cast_call        a call through a cast function type, such as ((void (*)(int))f)(a) or (*(void (*)(int))f)(a)
  forced_call      a local function pointer that only ever holds one function and is only called, such as
                   void (*f)(int) = Foo; f(a): the compiler calls Foo either way, so the pointer only stops it from
                   inlining Foo
  constant_test    if (0), if (1) or while (0); while (1) is a plain loop
  empty_statement  a lone ;, or an if, for or while (not the end of a do) with an empty body
  empty_block      { then } inside a function body, on one line or on two
                   The empty body of an endless loop, while (1) or for (;;), is neither: it is the hang itself. Nor is
                   that of a for or while whose head calls a function, such as while (Busy()) ;: the calls are the
                   loop's work.
  lone_conditional a ?: that is a whole statement, such as p ? f(p) : 0;: plain C writes an if, and the form copies
                   the code a delete compiles to
  unused_local     a local that is declared and never used again: it only fills the frame
  self_assignment  a variable set to itself, such as x = x;: it does nothing
  unused_label     a label that no goto names, and no jump of an __asm block
  address_number   the address of a DAT_ that is not a multiple of 4 cast to an integer, such as (int)&DAT_04000002:
                   such a number is nearly always a flag or a count, not the address of a global. Also the address of
                   an element of a tree global that is one bit, such as (long)&vertex_al_hrp_reg_l[112] for 0x2100000:
                   a number of one bit that is not a global's start is a flag
  constant_global  a float or double DAT_ declared at an address of read-only data (constant_globals): the compiler
                   puts the source's literals there, so the source wrote a literal

In a function that builds with /Od (Tree.is_debug), self_assignment is plain C: x = x; loads and stores there. So is
forced_call: /Od stores the pointer and calls through it. So is
the empty body of an if, for or while: /Od keeps the test and the jump, so the code shows it. So is
do { ... } while (0) with a break of its own (leaves_early): /Od keeps the test, and the break needs the loop. An
unused_local still counts at /Od: it gets a stack slot, but the code cannot show that the source declared it, so it only
fills the frame. One with a start value, such as float x = 0.0f;, does not count there: /Od keeps the store, so the
code shows it. A float literal in arithmetic or a comparison compiles to a qword
operand there, so a float DAT_ that the code uses so is a float object (constant_globals).

llm.py --refuse-fakematch refuses a 100% try with one of them. A function at 100% with one counts as matched only
through a trick: checker gives tools/tricks.py the kinds. Standard library only.

data/proven-forms.csv lists the forms that look like a trick and that the game's code proves the source had
(proven_forms). checker leaves out an unused_local, an address_pun or a lone_conditional that a row names.
"""

import csv
import math
import re
from collections.abc import Callable
from pathlib import Path
from typing import NamedTuple

import names
import pe
import progress

PROVEN_FORMS = Path("data") / "proven-forms.csv"  # under the tree's root
PROVEN_KINDS = ("unused_local", "volatile_global", "address_pun", "lone_conditional")
KEYWORDS = {"return", "goto", "else", "case", "default", "break", "continue", "do", "if", "while", "for", "switch",
            "sizeof", "delete", "new", "throw"}
QUALIFIER = r"(?:(?:const|unsigned|signed|struct|union|enum|volatile|register)\s+)*"
TYPE_NAME = r"(?:[\w\s]|::|<(?:[^<>]|<[^<>]*>)*>)+"  # a type's words, maybe qualified (A::B) or a template (A<B>)
DECLARATOR = re.compile(r"\s*((?:\*\s*)*)([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*)(?:=.*)?$", re.S)
STRUCT_BODY = re.compile(r"(?:(?:static|const|volatile|typedef)\s+)*(?:struct|union|class|enum)\b[^;=()]*\{$")
DECLARATION = re.compile(rf"^\s*({QUALIFIER}[A-Za-z_]\w*)\b\s*(\*?[\s*]*[A-Za-z_].*);\s*$")
PATTERNS = {
    # A cast right before the address, a pointer cast on a sum in parentheses that holds it, a pointer cast on a value
    # that the address is added to, or the address plus a scaled index, either way round.
    "raw_address": re.compile(r"\)\s*\(?\s*(0x[0-9a-fA-F]{6,8})\b"
                              r"|\*\s*\)\s*\((?:[^()]|\([^()]*\))*?\b(0x[0-9a-fA-F]{6,8})\b"
                              r"|\*\s*\)\s*(?:\((?:[^()]|\([^()]*\))*\)|[A-Za-z_]\w*(?:\[[^\]]*\]|\.\w+|->\w+)*)"
                              r"\s*[-+]\s*(0x[0-9a-fA-F]{6,8})\b"
                              r"|\b(0x[0-9a-fA-F]{6,8})\s*\+\s*(?:\(\s*\w+\s*\)\s*)?[A-Za-z_][\w.>\[\]-]*\s*\*\s*"
                              r"(?:0x[0-9a-fA-F]+|\d+)\b"
                              r"|\b[A-Za-z_][\w.>\[\]-]*\s*\*\s*(?:0x[0-9a-fA-F]+|\d+)\s*\+\s*(0x[0-9a-fA-F]{6,8})\b"),
    "index_game": re.compile(r"(?<!&)&(?!&)\s*[\w.>-]+\s*\[[^\]]+\]\s*[-+]\s*(?:0x[0-9a-fA-F]+|\d+)"),
    # The & follows an operator, so it takes an address: a bitwise and follows a value. reinterpret_cast<T>(&x) is an
    # address_pun. A cast before the &, as in (char *)&x + i, is CAST_ADDRESS.
    "neighbor_address": re.compile(r"(?:^|(?<!>)\(|[=,?:]|\breturn)\s*&\s*[A-Za-z_]\w*\s*"
                                   r"(?:\)\s*\[|[-+]\s*(?:0x[0-9a-fA-F]+|\d+)\b)"),
    # A pointer type, maybe qualified or a template, to an array or a function, then maybe casts to void * or char *,
    # then maybe a (, then &. Or a cast to a pointer on an address that a -> or [ then reads through: ((T *)&x)->m.
    "address_pun": re.compile(rf"\*\s*\(\s*{TYPE_NAME}[\s*]*(?:\(\s*\*+\s*\)\s*(?:\[[^\]]*\]|\([^()]*\))?)?\s*\)"
                              r"\s*(?:\(\s*(?:void|(?:unsigned\s+)?char)\s*\*\s*\)\s*)*\(?\s*&\s*\w"
                              rf"|\(\s*\(\s*{TYPE_NAME}\*[\s*]*\)"
                              r"\s*(?:\(\s*(?:void|(?:unsigned\s+)?char)\s*\*\s*\)\s*)*\(?\s*&\s*\w[\w.>\[\]\s-]*\)"
                              r"\s*(?:->|\[)"
                              r"|reinterpret_cast\s*<(?:[^<>]|<[^<>]*>)*\*\s*>\s*\(\s*&\s*\w"),
    # In C, ((T)x)(a) is only ever a call through a cast, whether T is spelled out or a typedef. A field is left out:
    # the struct fixes its type, so a callback in a void * field needs the cast.
    "cast_call": re.compile(r"\(\s*\*?\s*\(\s*[\w\s*]+(?:\(\s*(?:__\w+\s*)?\*\s*\)\s*\([^()]*\))?\s*\)"
                            r"\s*&?\s*(?:\w+|\(\s*\w+\s*\))\s*\)\s*\("
                            r"|reinterpret_cast\s*<[^<>]*\(\s*(?:__\w+\s*)?\*\s*\)[^<>]*>\s*\(\s*&?\s*\w+\s*\)\s*\("),
    "constant_test": re.compile(r"\b(?:if\s*\(\s*[01]\s*\)|while\s*\(\s*0\s*\))"),
    "self_assignment": re.compile(r"^\s*((?:\*\s*)*[A-Za-z_](?:\w|\.|->|\[[^\]]*\])*)\s*=\s*\1\s*;\s*$"),
    "address_number": re.compile(r"\(\s*(?:unsigned\s+)?(?:int|long)\s*\)\s*&\s*DAT_[0-9a-fA-F]{7}[^\W048cC]\b"),
}
# A cast on the address of a variable or of a member of one, then +, - or the end of the sum, as in (char *)&x + i,
# (char *)&x.y.z + i or i + (char *)&x: group 1 is the cast's type words, 2 its stars, 3 the variable, 4 the members and
# 5 the sign. An element, as in (char *)&x[1] + i, is left out.
SUM_NEXT = r"\s*(?:([-+])(?![-+=>])|(?=[)\],;]))"
CAST_ADDRESS = re.compile(r"\(\s*((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*((?:\*\s*)*)\)\s*&\s*([A-Za-z_]\w*)"
                          r"((?:\s*\.\s*[A-Za-z_]\w*)*)" + SUM_NEXT)
# The same on an array, on an element of one or on a member of an element, as in (char *)x + i or (char *)&x[0].y + i:
# groups as in CAST_ADDRESS, with the index in 4.
CAST_ELEMENT = re.compile(r"\(\s*((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*((?:\*\s*)*)\)\s*"
                          r"(?:&\s*(?=[A-Za-z_])|(?=[A-Za-z_]\w*\s*[-+)\],;]))([A-Za-z_]\w*)"
                          r"((?:\s*\[[^\[\]]*\])*(?:\s*\.\s*[A-Za-z_]\w*)*)" + SUM_NEXT)
# The address of an element of an array at literal indexes, then +, as in &x[4][2] + i: group 1 is the array, 2 the
# indexes.
ELEMENT_ADDRESS = re.compile(r"&\s*([A-Za-z_]\w*)((?:\s*\[\s*(?:0[xX][0-9a-fA-F]+|\d+)\s*\])+)\s*\+(?![+=])")
# A read of an array at a number through another pointer type, as in *(int *)(x + 4): group 1 is the type words, 2 the
# stars, 3 the array.
ARRAY_PUN = re.compile(r"\*\s*\(\s*((?:[A-Za-z_]\w*\s+)*[A-Za-z_]\w*)\s*((?:\*\s*)+)\)\s*"
                       r"\(\s*([A-Za-z_]\w*)\s*\+\s*(?:0[xX][0-9a-fA-F]+|\d+)\s*\)")
INTEGER_CASTS = (set(names.SCALAR_SIZES) - {"float", "double", "bool"}) | {"unsigned", "signed"}
OFFSET_END = set(")]},;?:=<>&|^!")  # what ends an offset: a closing bracket, or an operator that binds less than +
OFFSET_START = set("([{,;?:=<>&|^!")  # what an offset before an address starts after, as OFFSET_END ends one after it
ADDED_TO = re.compile(r"(?<![\w.])([A-Za-z_]\w*)\s*\)?\s*[-+]\s*$")  # a name, maybe in parentheses, then + or -
NUMBER = re.compile(r"(?<![\w.])(0[xX][0-9a-fA-F]+|[1-9]\d*|0)[uUlL]*(?![\w.])")  # an integer, not part of a float
LABEL = re.compile(r"^\s*([A-Za-z_]\w*)\s*:\s*;?\s*$")
GOTO = r"\b(?:goto|j[a-z]{1,4}|loop[a-z]{0,2})\s+"  # a goto, or a jump of an __asm block
HEAD = re.compile(r"\s*(if|for|while)\s*\(")
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")  # a name then (: a call, unless the name is one of KEYWORDS
EMPTY_BLOCK = re.compile(r"\{\s*\}")
# an integer cast on the address of an element of a global at a literal index: group 1 is the global, 2 the index. An
# element of an element, as in &x[1][2], is left out.
ELEMENT_NUMBER = re.compile(r"\(\s*(?:unsigned\s+)?(?:int|long)\s*\)\s*&\s*([A-Za-z_]\w*)\s*\[\s*"
                            r"(0[xX][0-9a-fA-F]+|[1-9]\d*)\s*\](?!\s*\[)")
DEBUG_PLAIN = {"self_assignment", "forced_call"}  # the kinds that are plain C at /Od
# a local function pointer's declaration: group 1 is its name, 2 its start value when that is a plain name
FUNCTION_POINTER = re.compile(r"^\s*[A-Za-z_][\w\s*:]*\(\s*(?:__\w+\s*)?\*\s*([A-Za-z_]\w*)\s*\)\s*\([^;=]*\)"
                              r"\s*(?:=\s*&?\s*([A-Za-z_][\w:]*)\s*)?;")
DAT_NAME = re.compile(r"DAT_([0-9a-f]{8})")  # a global's placeholder name, which holds its address
FLOAT_GLOBAL = re.compile(r"^\s*(?:extern\s+)?(?:const\s+)?(float|double)\s+(?:const\s+)?DAT_([0-9a-fA-F]{8})\s*;\s*$")
ARITHMETIC_BEFORE = re.compile(r"(?:[-+*/%<>]|[-+*/%<>=!]=)$")  # an operator or a compound assignment
ARITHMETIC_AFTER = re.compile(r"[-+*/%<>]|[=!]=")
CAST_BEFORE = re.compile(r"\(\s*[A-Za-z_][\w\s]*\**\s*\)$")  # such as (float) or (struct task *)
CALL_PAREN = re.compile(r"[\w)\]]\s*\($")  # the ( of a call, an if or a while: no grouping


class Tree(NamedTuple):
    """What found knows of the tree: whether a number is the address of a function or a global it knows
    (address_test), the definition of each global by name without its initializer, the types header that sizes
    them, and whether the function at an address builds with /Od (debug_test)."""
    is_address: Callable[[int], bool]
    definitions: dict[str, str]
    types: names.Types
    is_debug: Callable[[int], bool]
    addresses: dict[str, int] = {}  # the address of each global by name, when the tree has it

    def is_debug_function(self, func: list[str]) -> bool:
        """Whether FUNC, a definition's lines from its annotation on, builds with /Od."""
        head = names.annotation().match(func[0])
        return bool(head) and self.is_debug(int(head[2], 16))

    def with_addresses(self, addresses: set[int]) -> "Tree":
        """This tree, with ADDRESSES as addresses it knows too."""
        return self._replace(is_address=lambda address: address in addresses or self.is_address(address))

    def with_decls(self, decls: list[str]) -> "Tree":
        """This tree, with the globals that DECLS, a try's declaration lines, declare as extern: their definitions,
        and the bytes of each DAT_ among them as addresses it knows, since its name holds its address."""
        declared = dict(names.local_declarations("\n".join(decls))[1])
        placed = [(int(m[1], 16), names.global_size(definition, name, self.types))
                  for name, definition in declared.items() if (m := DAT_NAME.fullmatch(name))]
        known = address_test(set(), placed)
        return self._replace(is_address=lambda address: known(address) or self.is_address(address),
                             definitions={**self.definitions, **declared})

    def size(self, name: str, members: list[str] = ()) -> int:
        """The bytes of the global NAME, or of its member at the path MEMBERS, as ["pos", "x"] for NAME.pos.x. 0 when
        the tree has no such global or does not know the size."""
        definition = self.definitions.get(name)
        for member in members:
            if not definition:
                return 0
            base = names.element_layout(definition, name, self.types)[0]
            definition, name = self.types.member(base, member), member
        return names.global_size(definition, name, self.types) if definition else 0

    def element_address(self, name: str, index: int) -> int | None:
        """The address of element INDEX of the global NAME, or None when the tree has no address for it or does not
        know the size of an element: a step of the first index is the bytes of one element with its inner counts."""
        address = self.addresses.get(name)
        if address is None and (m := DAT_NAME.fullmatch(name)):
            address = int(m[1], 16)
        definition = self.definitions.get(name)
        if address is None or not definition:
            return None
        _, element, counts = names.element_layout(definition, name, self.types)
        if element is None or not counts or None in counts[1:]:
            return None
        return address + index * element * math.prod(counts[1:])

    def is_pointer(self, name: str) -> bool:
        """Whether the global NAME is a pointer or an array: a number added to it is an offset."""
        definition = self.definitions.get(name)
        if not definition:
            return False
        base, _, counts = names.element_layout(definition, name, self.types)
        return base.endswith("*") or bool(counts)


def head_parts(line: str) -> tuple[str, str, str] | None:
    """(keyword, inside, rest) of LINE when it starts with an if, for or while: the text inside its parentheses and
    the text after them, stripped. None for another line, or when the parentheses close on a later line."""
    m = HEAD.match(line)
    if not m:
        return None
    depth = 1
    for i in range(m.end(), len(line)):
        depth += (line[i] == "(") - (line[i] == ")")
        if depth == 0:
            return m[1], line[m.end():i], line[i + 1:].strip()
    return None


def plain_empty(head: tuple[str, str, str] | None, debug: bool) -> bool:
    """Whether an empty body is plain C. HEAD is the head_parts of the if, for or while that the body belongs to, or
    None when it belongs to none. The body of an endless loop, while (1) or for (;;), is the hang itself. The calls in
    the head of a for or while are the loop's work. In a /Od function (DEBUG), the test and the jump of any head stay
    in the code, so the code shows the body."""
    if not head:
        return False
    keyword, inside, _ = head
    endless = "".join(inside.split()) == {"while": "1", "for": ";;"}.get(keyword)
    return debug or endless or (keyword != "if" and any(m[1] not in KEYWORDS for m in CALL.finditer(inside)))


def leaves_early(lines: list[str], end: int) -> bool:
    """Whether LINES[END], blanked like the lines before it, is the `} while (0);` of a do block that a break or a
    return leaves. A break in a loop or a switch inside the block leaves that one, a return leaves them all."""
    if not re.match(r"\s*\}\s*while\s*\(\s*0\s*\)", lines[end]):
        return False
    blocks, prior = [], ""  # [whether a break leaves the block, whether a break or a return does] of the open blocks
    for m in re.finditer(r"[{}]|[^{}\n]+", "\n".join(lines[:end])):
        if m[0] == "{":
            blocks.append([bool(re.match(r"\s*(?:do|for|while|switch)\b", prior)), False])
        elif m[0] == "}":
            blocks.pop()
        elif re.search(r"\bbreak\s*;", m[0]):
            for block in reversed(blocks):
                if block[0]:
                    block[1] = True
                    break
        elif re.search(r"\breturn\b", m[0]):
            for block in blocks:
                block[1] = True
        if m[0].strip():
            prior = m[0]
    return bool(blocks) and blocks[-1][1]


def lone_conditional(line: str) -> bool:
    """Whether LINE, a blanked line, is a statement that is a ?: as a whole: a ? outside brackets with no assignment
    before it, in a line that does not return it."""
    statement = line.strip()
    if not statement.endswith(";") or re.match(r"(?:return|case)\b", statement):
        return False
    depth, outside = 0, []
    for c in statement:
        depth += (c in "([{") - (c in ")]}")
        outside.append(" " if depth else c)
    # <<= and >>= assign; ==, !=, <= and >= compare
    top = re.sub(r"[=!<>]=", "  ", "".join(outside).replace("<<=", "=").replace(">>=", "="))
    return "?" in top and "=" not in top[:top.index("?")] and bool(top[:top.index("?")].strip())


def split_top(text: str, sep: str = ",") -> list[str]:
    """TEXT split at each SEP outside brackets and parentheses."""
    parts, depth, start = [], 0, 0
    for i, c in enumerate(text):
        depth += c in "([{"
        depth -= c in ")]}"
        if c == sep and depth == 0:
            parts.append(text[start:i])
            start = i + 1
    return parts + [text[start:]]


def declared(line: str) -> list[tuple[str, str]]:
    """[(name, type)] of a declaration LINE such as `struct task *tp, *other;`, else []. The type keeps the stars of
    each declarator and drops arrays: `struct task *`."""
    m = DECLARATION.match(line)
    if not m or m.group(1).split()[0] in KEYWORDS:
        return []
    base = " ".join(m.group(1).split())
    found = []
    for part in split_top(m.group(2)):
        d = DECLARATOR.match(part)
        if not d:
            return []
        stars = d.group(1).replace(" ", "")
        found.append((d.group(2), f"{base} {stars}".strip() if stars else base))
    return found


def float_global(line: str) -> tuple[int, int] | None:
    """(address, width) of the float or double DAT_ that the declaration LINE declares, else None."""
    m = FLOAT_GLOBAL.match(line)
    return (int(m.group(2), 16), 4 if m.group(1) == "float" else 8) if m else None


def in_arithmetic(text: str, name: str) -> bool:
    """Whether TEXT, code, uses NAME as an operand of arithmetic or a comparison, such as x * NAME, (float)NAME < y or
    x += NAME. Casts and parentheses around NAME do not hide it, and the parentheses of a call end it."""
    text = names.blank_literals(text)
    for m in re.finditer(rf"\b{re.escape(name)}\b", text):
        before, after = text[:m.start()].rstrip(), text[m.end():].lstrip()
        while True:
            if cast := CAST_BEFORE.search(before):
                before = before[:cast.start()].rstrip()
            elif before.endswith("(") and after.startswith(")") and not CALL_PAREN.search(before):
                before, after = before[:-1].rstrip(), after[1:].lstrip()
            else:
                break
        if ARITHMETIC_BEFORE.search(before) or ARITHMETIC_AFTER.match(after):
            return True
    return False


def constant_globals(decls: list[str], literal_at: Callable[[int, int], str | None], text: str = "",
                     debug: bool = False) -> list[tuple[str, str]]:
    """[("constant_global", line)] of the declarations in DECLS of a float or double DAT_ that LITERAL_AT, given
    its address and width, finds a literal at: it gives None for an address that is not read-only data. In a /Od
    function (DEBUG), a float that TEXT, its code, uses in arithmetic or a comparison does not count: a float literal
    there compiles to a qword operand, so the exe's dword operand is a float object."""
    return [("constant_global", line.strip()) for line in decls if (at := float_global(line)) and literal_at(*at)
            and not (debug and at[1] == 4 and in_arithmetic(text, re.search(r"DAT_\w+", line)[0]))]


def statements(lines: list[str], start: int) -> list[tuple[str, int]]:
    """(text, index of its first line) of each statement in LINES from START on, split at each `;` outside brackets.
    A statement runs on over lines up to one that ends in `;`, `{`, `}` or `:`. A blank line or a preprocessor line
    ends the one before it and holds none."""
    found, pending, first = [], [], start
    for i, line in enumerate([*lines[start:], ""], start):  # the blank line at the end ends the last statement
        line = line.strip()
        if line and not line.startswith("#"):
            if not pending:
                first = i
            pending.append(line)
        if pending and (not line or line.startswith("#") or line.endswith((";", "{", "}", ":"))):
            found += [(text, first) for text in split_top(" ".join(pending), ";")]
            pending = []
    return found


def variable_types(func_lines: list[str], at: int) -> tuple[dict[str, str], list[tuple[str, int]]]:
    """name: type of each parameter and local of the function whose signature is FUNC_LINES[AT], and the locals as
    (name, index of the line its statement starts on). A line can declare several, as in `int x; int y;`, and a
    declaration can run over lines. The fields of a struct that the body defines are no locals."""
    sig = func_lines[at]
    params = sig[sig.index("(") + 1:sig.rindex(")")]
    types = {}
    for p in split_top(params):
        for name, kind in declared(p.strip() + ";"):
            types[name] = kind
    locals_, depth = [], 0  # depth: how many struct bodies are open
    for statement, i in statements(func_lines, at + 1):
        if STRUCT_BODY.match(statement):
            depth += 1
        elif depth and statement.startswith("}"):
            depth -= 1
        if depth:
            continue
        for name, kind in declared(statement + ";"):
            types[name] = kind
            locals_.append((name, i))
    return types, locals_


def number_value(text: str) -> int | None:
    """The value of TEXT when it is one integer literal, as in 0x1c or 4u, else None."""
    m = NUMBER.fullmatch(text.strip())
    return int(m[1], 0) if m else None


def offset_text(line: str, start: int) -> str:
    """The offset that LINE adds from START on: its text up to a closing bracket or an operator of OFFSET_END outside
    brackets, or to the line's end. The > of a -> belongs to a member."""
    depth = 0
    for i in range(start, len(line)):
        if line[i] in "([{":
            depth += 1
        elif depth == 0 and line[i] in OFFSET_END and line[i - 1:i + 1] != "->":
            return line[start:i]
        elif line[i] in ")]}":
            depth -= 1
    return line[start:]


def text_before(line: str, end: int) -> str:
    """What LINE adds up before END: its text back to an opening bracket or an operator of OFFSET_START outside
    brackets, or to the line's start, without the + at its end. Empty when no + stands right before END."""
    text = line[:end].rstrip()
    if not text.endswith("+"):
        return ""
    depth = 0
    for i in range(len(text) - 1, -1, -1):
        if text[i] in ")]}":
            depth += 1
        elif depth == 0 and text[i] in OFFSET_START and text[i - 1:i + 1] != "->":
            return text[i + 1:-1]
        elif text[i] in "([{":
            depth -= 1
    return text[:-1]


def offset_terms(m: re.Match, line: str) -> list[str]:
    """The terms that LINE adds to the address that M matches: those after it, and those before it as in
    i * 4 + (char *)&x."""
    after = offset_text(line, m.end()) if m[5] else ""
    return [term for text in (text_before(line, m.start()), after) for term in split_top(text, "+") if term.strip()]


def term_bytes(term: str, unit: int) -> int:
    """The bytes that TERM, a term of an offset in steps of UNIT bytes, moves for one step of its index: UNIT times
    its value for a number, times the product of its numbers for a product such as i * 4, else UNIT."""
    numbers = [value for factor in split_top(term, "*") if (value := number_value(factor)) is not None]
    return math.prod(numbers) * unit if numbers else unit


def cast_unit(words: str, stars: str, types: names.Types) -> int | None:
    """The bytes that one step moves after a cast to WORDS STARS, such as `unsigned char` and `*`: the size of what a
    pointer points to, 1 for an integer, or None when TYPES does not know it."""
    base, stars = " ".join(words.split()), stars.replace(" ", "")
    if stars:
        return names.element_size(f"{base} {stars[1:]}".rstrip(), types)
    return 1 if base in INTEGER_CASTS else None


def past_bytes(m: re.Match, line: str, tree: Tree) -> bool:
    """Whether the CAST_ADDRESS match M on LINE moves the address of a tree global, or of a member of one, out of its
    bytes: back, or on by its size or more, at once or for one step of an index. A global, a member or a cast step of
    unknown size is not judged."""
    size, unit = tree.size(m[3], re.findall(r"\w+", m[4])), cast_unit(m[1], m[2], tree.types)
    if not size or unit is None:
        return False
    return m[5] == "-" or any(term_bytes(term, unit) >= size for term in offset_terms(m, line))


def foreign_step(m: re.Match, line: str, tree: Tree) -> bool:
    """Whether the CAST_ELEMENT match M on LINE walks a tree global's array with an index whose step
    is longer than an element and no number of elements. A number alone is no index. An array or a cast step of
    unknown size is not judged."""
    definition, unit = tree.definitions.get(m[3]), cast_unit(m[1], m[2], tree.types)
    if not definition or unit is None:
        return False
    _, element, counts = names.element_layout(definition, m[3], tree.types)
    if not element or not counts:
        return False
    steps = [term_bytes(term, unit) for term in offset_terms(m, line)
             if number_value(term) is None and "*" in term]
    return any(step > element and step % element for step in steps)


def past_last(m: re.Match, line: str, tree: Tree) -> bool:
    """Whether the ELEMENT_ADDRESS match M on LINE adds an index to the address of the last element of a tree global's
    array, or of one past it: a number alone is no index."""
    definition = tree.definitions.get(m[1])
    if not definition:
        return False
    counts = names.element_layout(definition, m[1], tree.types)[2]
    at = [int(index, 0) for index in re.findall(r"\w+", m[2])]
    last = len(at) == len(counts) and None not in counts and all(i >= n - 1 for i, n in zip(at, counts))
    return last and any(number_value(term) is None for term in split_top(offset_text(line, m.end()), "+"))


def array_pun(m: re.Match, tree: Tree) -> bool:
    """Whether the ARRAY_PUN match M reads a tree global's array as another type than that of its elements."""
    definition = tree.definitions.get(m[3])
    if not definition:
        return False
    element, _, counts = names.element_layout(definition, m[3], tree.types)
    read = m[1] + m[2].replace(" ", "")[1:]
    return bool(counts) and "".join(read.split()) != "".join(re.sub(r"\bconst\b", "", element).split())


def flag_element(m: re.Match, tree: Tree) -> bool:
    """Whether the ELEMENT_NUMBER match M is the address of an element of a tree global that is one bit: such a number
    is a flag, so the source wrote it as a number."""
    address = tree.element_address(m[1], int(m[2], 0))
    return address is not None and address.bit_count() == 1


def forced_calls(lines: list[str], signature: str, tree: Tree) -> list[int]:
    """The index in LINES, the blanked lines of a function's body, of each local function pointer that only ever holds
    one function and is only called. A pointer that takes the value of a variable is left out: SIGNATURE, the locals or
    the TREE's globals declare that one."""
    text = "\n".join(lines)
    found = []
    for i, line in enumerate(lines):
        if not (m := FUNCTION_POINTER.match(line)) or line.split()[0] in KEYWORDS:
            continue
        name = re.escape(m[1])
        rest = "\n".join([*lines[:i], line[m.end():], *lines[i + 1:]])
        values = re.findall(rf"(?<![\w.>]){name}\s*=(?!=)\s*&?\s*([^;]*?)\s*;", rest) + ([m[2]] if m[2] else [])
        calls = re.findall(rf"(?<![\w.>]){name}\s*\(|\(\s*\*\s*{name}\s*\)\s*\(", rest)
        uses = re.findall(rf"(?<!\.)(?<!->)\b{name}\b", rest)
        if len(values) != 1 or not calls or len(uses) != len(calls) + len(values) - bool(m[2]):
            continue
        value = values[0]
        if not re.fullmatch(r"[A-Za-z_][\w:]*", value) or value in tree.definitions:
            continue
        is_variable = re.compile(rf"\*\s*{re.escape(value)}\s*\)\s*\("
                                 rf"|\b[A-Za-z_]\w*[\s*]+{re.escape(value)}\s*[;=,)\[]")
        if not is_variable.search(signature) and not is_variable.search(text):
            found.append(i)
    return found


def added_to_pointer(before: str, variables: dict[str, str], tree: Tree) -> bool:
    """Whether the number after BEFORE, the text of a line up to it, is added to a pointer or an array: then it is an
    offset, not an address. A name is a parameter or local of VARIABLES (variable_types), else a tree global."""
    m = ADDED_TO.search(before)
    if not m:
        return False
    return variables[m[1]].endswith("*") if m[1] in variables else tree.is_pointer(m[1])


def found(func: list[str], at: int, in_image: Callable[[int], bool], tree: Tree) -> list[tuple[str, str]]:
    """[(kind, line)] of the fake match lines in FUNC, a definition's lines from its annotation to the line that closes
    its body (names.definition_end), whose signature is FUNC[AT], each once. A kind of DEBUG_PLAIN does not count in a
    /Od function. IN_IMAGE says whether an address is in the exe, TREE what the tree knows (read_tree). The line of an
    unused_local is the local's name."""
    debug = tree.is_debug_function(func)
    plain = DEBUG_PLAIN if debug else set()
    clean = names.blank_literals("\n".join(func)).split("\n")
    body = range(at + 1, len(clean))
    text = "\n".join(clean[at + 1:])
    variables, locals_ = variable_types(clean, at)
    hits = []
    for i in body:
        line, source = clean[i], func[i].strip()
        for kind, pattern in PATTERNS.items():
            for m in pattern.finditer(line):
                if kind != "raw_address" or (in_image(int(m[m.lastindex], 16))
                                             and not added_to_pointer(line[:m.start(m.lastindex)], variables, tree)):
                    if kind != "constant_test" or not (debug and leaves_early(clean, i)):
                        hits.append((kind, source))
        if any(m[3] not in variables and past_bytes(m, line, tree) for m in CAST_ADDRESS.finditer(line)):
            hits.append(("neighbor_address", source))
        if any(m[1] not in variables and past_last(m, line, tree) for m in ELEMENT_ADDRESS.finditer(line)):
            hits.append(("neighbor_address", source))
        if any(m[3] not in variables and foreign_step(m, line, tree) for m in CAST_ELEMENT.finditer(line)):
            hits.append(("foreign_step", source))
        if any(m[3] not in variables and array_pun(m, tree) for m in ARRAY_PUN.finditer(line)):
            hits.append(("address_pun", source))
        if any(flag_element(m, tree) for m in ELEMENT_NUMBER.finditer(line)):
            hits.append(("address_number", source))
        if any(tree.is_address(int(m[1], 0)) for m in NUMBER.finditer(line)):
            hits.append(("raw_address", source))
    for i in body:
        line, source = clean[i], func[i].strip()
        prior = next((clean[j].strip() for j in range(i - 1, at, -1) if clean[j].strip()), "")
        # The body is what follows a head on its line, else the line: then it belongs to a head that ends the line above.
        own, above = head_parts(line), head_parts(prior)
        if own:
            head, rest = own, own[2]
        else:
            head, rest = (above if above and not above[2] else None), line.strip()
        do_end = bool(own) and own[0] == "while" and prior == "}"
        opens = rest == "{" and i + 1 < len(clean) and clean[i + 1].strip() == "}"
        if not plain_empty(head, debug):
            if rest == ";" and not do_end:
                hits.append(("empty_statement", source))
            if i > at + 1 and (opens or EMPTY_BLOCK.fullmatch(rest)):
                hits.append(("empty_block", source))
        if lone_conditional(line):
            hits.append(("lone_conditional", source))
        label = LABEL.match(line)
        if label and label[1] != "default" and not re.search(rf"{GOTO}{label[1]}\b", text):
            hits.append(("unused_label", source))
    hits += [("forced_call", func[at + 1 + i].strip()) for i in forced_calls(clean[at + 1:], clean[at], tree)]
    for name, _ in locals_:
        # p->name and p.name are members, not uses. The group holds the = of a start value.
        uses = re.findall(rf"(?<!\.)(?<!->)\b{name}\b(\s*=(?!=))?", text)
        if len(uses) == 1 and not (debug and uses[0]):
            hits.append(("unused_local", name))
    return [hit for hit in dict.fromkeys(hits) if hit[0] not in plain]


def address_test(function_starts: set[int], globals_: list[tuple[int, int]]) -> Callable[[int], bool]:
    """Whether a number is an address the tree knows: one of FUNCTION_STARTS, or the start, a byte or the end of one of
    GLOBALS_, (address, size) pairs that do not overlap. A global of size 0, whose size is unknown, counts at its start
    alone. A number of one bit counts only at a start: inside a global or at its end it is a flag, such as 0x2000000
    in a 208-byte array at 0x1ffffd0."""
    starts = set(function_starts) | {address for address, _ in globals_}
    ranges = sorted((address, address + size + 1) for address, size in globals_)
    return lambda address: address in starts or (address.bit_count() != 1 and pe.in_ranges(ranges, address))


def table_test(image: pe.Image, function_starts: set[int]) -> Callable[[int], bool]:
    """Whether a number is the address of a table of functions, such as a vtable: a multiple of 4 in IMAGE's read-only
    data whose first 4 bytes are one of FUNCTION_STARTS."""
    def is_table(address: int) -> bool:
        return (address % 4 == 0 and image.is_read_only_data(address)
                and int.from_bytes(image.read(address, 4), "little") in function_starts)

    return is_table


def debug_test(groups: list[dict]) -> Callable[[int], bool]:
    """Whether the function at an address builds with /Od: the flags of its codegen group in GROUPS have it."""
    def is_debug(address: int) -> bool:
        group = progress.codegen_group(groups, address)
        return group is not None and "/Od" in group["flags"].split()

    return is_debug


def direct_targets(rows) -> set[int]:
    """The addresses that the exe reads or writes as such, from tools/accesses.py's ROWS: a bare number that is one is
    the address of a global, though the tree may not declare it yet. A taken address, as in push 0x2000000, is left
    out: the same number can be a flag."""
    return {row.target for row in rows if row.form == "direct" and row.size}


def read_tree(root: Path) -> Tree:
    """The Tree at ROOT: the functions of data/functions.csv, the globals of its sources and of the files declgen
    wrote, sized with its types header, and the /Od functions of data/codegen-groups.csv."""
    types = names.Types(root / names.TYPES_H)
    named = [(address, name, definition)
             for address, definition in names.global_definitions(names.read_sources(root), names.previous(root))
             if (name := names.declared_name(definition))]
    is_address = address_test({function["address"] for function in progress.load_functions()},
                              [(address, names.global_size(definition, name, types))
                               for address, name, definition in named])
    return Tree(is_address, {name: definition for _, name, definition in named}, types,
                debug_test(progress.load_codegen_groups()), {name: address for address, name, _ in named})


def proven_forms(root: Path) -> set[tuple[str, int | None, str]]:
    """(kind, function address, name) of each row of ROOT's data/proven-forms.csv: a form that the checks count as a
    trick and that the game's code proves the source had. An `unused_local` row names the function and the local, an
    `address_pun` or `lone_conditional` row the function and the whole line. A `volatile_global` row names the global
    and no function. A tree without the file has none. A row of another kind or with no evidence stops the run."""
    path = root / PROVEN_FORMS
    if not path.exists():
        return set()
    with path.open(encoding="utf-8", newline="") as file:
        rows = list(csv.DictReader(file))
    for row in rows:
        if row["kind"] not in PROVEN_KINDS or not row["evidence"].strip():
            raise SystemExit(f"{PROVEN_FORMS.as_posix()}: the row of {row['name']} needs a kind of "
                             f"{', '.join(PROVEN_KINDS)} and its evidence")
    return {(row["kind"], int(row["function"], 16) if row["function"] else None, row["name"]) for row in rows}


def without_proven(hits: list[tuple[str, str]], func: list[str],
                   proven: set[tuple[str, int | None, str]]) -> list[tuple[str, str]]:
    """HITS (found) of the definition FUNC, whose first line is its annotation, without those that PROVEN
    (proven_forms) names for its address."""
    annotation = names.annotation().match(func[0])
    address = int(annotation[2], 16) if annotation else None
    return [hit for hit in hits if (hit[0], address, hit[1]) not in proven]


def checker(root: Path, game: Path) -> Callable[[list[str]], list[str]]:
    """The fake-match kinds of a definition, given its lines from its annotation on, in the tree at ROOT against the
    exe GAME: those of found, with the addresses the exe reads or writes as such (direct_targets) and of its tables of
    functions (table_test), without the forms that data/proven-forms.csv names (without_proven), and those of
    constant_globals for the float or double DAT_ at read-only data that its body names."""
    import accesses  # loads capstone, so only here

    proven = proven_forms(root)
    image = pe.Image(game)
    tree = read_tree(root).with_addresses(direct_targets(accesses.load(image)))
    is_table = table_test(image, {function["address"] for function in progress.load_functions()})
    tree = tree._replace(is_address=lambda address, known=tree.is_address: known(address) or is_table(address))
    floats = {name: definition + ";" for name, definition in tree.definitions.items()
              if float_global(definition + ";")}

    def kinds(func: list[str]) -> list[str]:
        at = names.signature_index(func)
        text = "\n".join(func)
        words = set(re.findall(r"\w+", text))
        hits = without_proven(found(func, at, image.contains, tree), func, proven)
        named = [line for name, line in floats.items() if name in words]
        return [kind for kind, _ in hits] + [kind for kind, _ in constant_globals(
            named, lambda address, width: image.is_read_only_data(address), text, tree.is_debug_function(func))]

    return kinds
