"""Tests of tools/endrefs.py: which operands just past an array's end, or whole elements before its start, the compare
names after the array on both sides.

run() returns the failures as "<case> gives <found>, not <wanted>". Each check builds a small reccmp database by hand,
with the code of one function on each side, and compares it with reccmp's FunctionComparator.
"""

import struct
import types
from unittest import mock

from reccmp.compare.db import EntityDb
from reccmp.compare.functions import FunctionComparator
from reccmp.cvdump.cvinfo import CvdumpTypeKey
from reccmp.cvdump.types import TypeInfo, TypeKind
from reccmp.types import EntityType, ImageId

import endrefs

ORIG_CODE, RECOMP_CODE = 0x00401000, 0x00501000  # the function on each side
LIST, OTHER = 0x00600000, 0x00600100  # two int[6] arrays in the game
PAIRS_AT = 0x00610000  # a game array of three 8-byte elements
OURS = 0x00700000  # where our build puts the arrays: LIST at OURS, OTHER at OURS + 0x100
INT6, INT, PAIRS, PAIR = CvdumpTypeKey(0x1000), CvdumpTypeKey(0x74), CvdumpTypeKey(0x1001), CvdumpTypeKey(0x1002)
INT1, ROWS = CvdumpTypeKey(0x1003), CvdumpTypeKey(0x1004)
WIDES, WIDE = CvdumpTypeKey(0x1005), CvdumpTypeKey(0x1006)
TYPES = {INT6: TypeInfo(INT6, TypeKind.ARRAY, 24, None), INT: TypeInfo(INT, TypeKind.SCALAR, 4, None),
         PAIRS: TypeInfo(PAIRS, TypeKind.ARRAY, 24, None), PAIR: TypeInfo(PAIR, TypeKind.SCALAR, 8, None),
         INT1: TypeInfo(INT1, TypeKind.ARRAY, 4, None), ROWS: TypeInfo(ROWS, TypeKind.ARRAY, 48, None),
         WIDES: TypeInfo(WIDES, TypeKind.ARRAY, 72, None), WIDE: TypeInfo(WIDE, TypeKind.SCALAR, 24, None)}
# PAIRS has three 8-byte elements, ROWS is int[2][6], WIDES has three 24-byte elements
ELEMENTS = {INT6: INT, PAIRS: PAIR, INT1: INT, ROWS: INT6, WIDES: WIDE}


class FakeTypes:
    """reccmp's type lookup, with TYPES as the types our PDB gives."""

    def get(self, key: CvdumpTypeKey) -> TypeInfo:
        return TYPES[key]

    def element_type(self, key: CvdumpTypeKey) -> CvdumpTypeKey:
        return ELEMENTS[key]

    def get_name_for_offset(self, key: CvdumpTypeKey, offset: int) -> str:
        return f"+{offset}"


class FakeImage:
    """One side's image: the code at its address. Our build has relocations, so on our side every address the code
    holds is one."""

    def __init__(self, start: int, code: bytes, relocated: bool):
        self.start, self.code, self.relocated = start, code, relocated
        self.imagebase = 0x400000
        self.sections = [types.SimpleNamespace(virtual_range=range(0x400000, 0x1000000))]

    def read(self, address: int, size: int) -> bytes:
        return self.code[address - self.start:][:size]

    def is_relocated_addr(self, address: int) -> bool:
        return self.relocated


class NoLines:
    def find_line_of_recomp_address(self, address: int) -> None:
        return None


def cmp(value: int) -> bytes:
    """cmp eax, VALUE"""
    return b"\x3d" + struct.pack("<I", value)


def lea(value: int, scale: int = 4) -> bytes:
    """lea ecx, [eax*SCALE + VALUE]"""
    return b"\x8d\x0c" + bytes([{1: 0x05, 2: 0x45, 4: 0x85, 8: 0xc5}[scale]]) + struct.pack("<I", value)


def load(value: int) -> bytes:
    """mov eax, [VALUE]"""
    return b"\xa1" + struct.pack("<I", value)


def immediate(value: int) -> bytes:
    """mov eax, VALUE"""
    return b"\xb8" + struct.pack("<I", value)


def comparator(globals_: list[tuple[int | None, int | None, str, dict]], orig: bytes,
               recomp: bytes) -> tuple[FunctionComparator, object]:
    """A comparator and the function to compare: ORIG at ORIG_CODE and RECOMP at RECOMP_CODE, each then a ret. Each
    of GLOBALS_ is (game address, our address, name, values): a global on both sides is matched."""
    orig, recomp = orig + b"\xc3", recomp + b"\xc3"
    db = EntityDb()
    db.bulk_insert(ImageId.ORIG, [(ORIG_CODE, {"type": EntityType.FUNCTION, "name": "Loop", "orig_size": len(orig)})]
                   + [(game, {"type": EntityType.DATA, "name": name, **values})
                      for game, _, name, values in globals_ if game is not None])
    db.bulk_insert(ImageId.RECOMP, [(RECOMP_CODE, {"type": EntityType.FUNCTION, "name": "Loop",
                                                   "recomp_size": len(recomp)})]
                   + [(ours, {"type": EntityType.DATA, "name": name, **values})
                      for _, ours, name, values in globals_ if ours is not None])
    db.bulk_match([(ORIG_CODE, RECOMP_CODE)] + [(game, ours) for game, ours, _, _ in globals_
                                                if game is not None and ours is not None])
    compare = FunctionComparator(db=db, lines_db=NoLines(), orig_bin=FakeImage(ORIG_CODE, orig, False),
                                 recomp_bin=FakeImage(RECOMP_CODE, recomp, True), report=lambda *args: None,
                                 types=FakeTypes())
    return compare, db.get(ImageId.ORIG, ORIG_CODE)


def compared(globals_, orig: bytes, recomp: bytes):
    """The result of reccmp's compare with endrefs, and without."""
    compare, match = comparator(globals_, orig, recomp)
    return endrefs.renaming(FunctionComparator.compare_function)(compare, match), compare.compare_function(match)


def first_lines(result) -> tuple[str, str]:
    """The first instruction of each side, as the diff shows it."""
    return result.diff.orig_inst[0][1], result.diff.recomp_inst[0][1]


def arrays(orig_size: int | None = None, key: CvdumpTypeKey = INT6) -> list[tuple[int, int, str, dict]]:
    """LIST and OTHER on both sides, and in our build a global right after each of them."""
    values = {"recomp_size": 24, "data_type": key, "orig_size": orig_size}
    return [(LIST, OURS, "list", values), (OTHER, OURS + 0x100, "other", values),
            (None, OURS + 24, "next", {"recomp_size": 4}), (None, OURS + 0x118, "after", {"recomp_size": 4})]


def check_past_end() -> list[str]:
    """A compare with the address just past the list, where the game has nothing and our build has another global,
    shows the same name on both sides."""
    result, before = compared(arrays(), cmp(LIST + 24), cmp(OURS + 24))
    found = (before.match_ratio, result.match_ratio, first_lines(result))
    wanted = (0.5, 1.0, ("cmp eax, list+24 (OFFSET)", "cmp eax, list+24 (OFFSET)"))
    return [] if found == wanted else [f"a compare past the end gives {found}, not {wanted}"]


def check_real_neighbour() -> list[str]:
    """The global that the game has right after the list, which our build puts elsewhere, keeps its name: our side
    does not point past the list."""
    neighbour = [(LIST + 24, OURS + 0x200, "count", {"recomp_size": 4})]
    globals_ = arrays()[:1] + neighbour
    compare, _ = comparator(globals_, b"", b"")
    found = endrefs.renames(compare.db, compare.types, endrefs.operands(immediate(LIST + 24), ORIG_CODE),
                            endrefs.operands(immediate(OURS + 0x200), RECOMP_CODE))
    result, _ = compared(globals_, immediate(LIST + 24) + cmp(1), immediate(OURS + 0x200) + cmp(2))
    lines = first_lines(result)
    failures = [] if found == ({}, {}) else [f"renames gives {found} for a real neighbour, not ({{}}, {{}})"]
    return failures + ([] if lines == ("mov eax, count (DATA)",) * 2 else [f"a real neighbour gives {lines}"])


def check_neighbour_and_end() -> list[str]:
    """A function that uses the global right after the list and also walks the list to its end, which is the same
    address in the game: the read shows the global, the compare shows the end of the list."""
    globals_ = arrays()[:1] + [(LIST + 24, OURS + 0x200, "count", {"recomp_size": 4})]
    result, _ = compared(globals_, load(LIST + 24) + cmp(LIST + 24), load(OURS + 0x200) + cmp(OURS + 24))
    past, _ = compared(globals_, load(LIST + 24) + cmp(LIST + 24), load(OURS + 24) + cmp(OURS + 24))
    failures = [] if result.match_ratio == 1.0 else [f"a list and the global after it give {result.match_ratio}, not 1"]
    return failures + (["a read past the end of the list matches a read of the next global"]
                       if past.match_ratio == 1.0 else [])


def check_other_array() -> list[str]:
    """The end of the list on one side and another address on the other differ: the end of another array, or an
    address next to the end of the list."""
    failures = []
    for game, ours in ((LIST + 24, OURS + 0x118), (LIST + 24, OURS + 20), (LIST + 24, OURS + 28),
                       (LIST + 20, OURS + 24), (LIST + 28, OURS + 24)):
        result, _ = compared(arrays(), cmp(game), cmp(ours))
        if result.match_ratio == 1.0:
            failures.append(f"0x{game:08x} against 0x{ours:08x} gives {first_lines(result)}, not a mismatch")
    return failures


def check_before_start() -> list[str]:
    """An index scaled by the element size from one element before the list shows the same name on both sides,
    though the game has a short global there and our build the end of a struct. A plain read there, an index of
    another scale, and an index from our build's own short keep their names."""
    globals_ = arrays() + [(LIST - 4, OURS + 0x300, "flag", {"recomp_size": 2}),
                           (None, OURS - 16, "block", {"recomp_size": 16})]
    result, before = compared(globals_, lea(LIST - 4), lea(OURS - 4))
    found = (before.match_ratio < 1.0, result.match_ratio, first_lines(result))
    wanted = (True, 1.0, ("lea ecx, [eax*4 + list-4 (OFFSET)]", "lea ecx, [eax*4 + list-4 (OFFSET)]"))
    failures = [] if found == wanted else [f"an index before the start gives {found}, not {wanted}"]
    compare, _ = comparator(globals_, b"", b"")
    for case, orig, recomp in (("a plain read", load(LIST - 4), load(OURS - 4)),
                               ("scale 1", lea(LIST - 4, 1), lea(OURS - 4, 1)),
                               ("scale 2", lea(LIST - 4, 2), lea(OURS - 4, 2)),
                               ("our own short", lea(LIST - 4), lea(OURS + 0x300))):
        renamed = endrefs.renames(compare.db, compare.types, endrefs.operands(orig, ORIG_CODE),
                                  endrefs.operands(recomp, RECOMP_CODE))
        if renamed != ({}, {}):
            failures.append(f"renames gives {renamed} for {case}, not ({{}}, {{}})")
    return failures


def check_made_scale() -> list[str]:
    """An index that a lea multiplied by 3 before the scale of 8 steps over 24-byte elements. From one element before
    the list it shows the same name on both sides, though the game has a short global there. Not with another
    register, nor when something else wrote the register in between."""
    globals_ = [(LIST, OURS, "wide", {"recomp_size": 72, "data_type": WIDES}),
                (LIST - 24, OURS + 0x300, "flags", {"recomp_size": 8})]
    times3, times3_ecx = b"\x8d\x04\x40", b"\x8d\x0c\x40"  # lea eax, [eax + eax*2] and lea ecx, [eax + eax*2]
    clear = b"\x31\xc0"  # xor eax, eax
    result, _ = compared(globals_, times3 + lea(LIST - 24, 8), times3 + lea(OURS - 24, 8))
    shown = result.diff.orig_inst[1][1]
    failures = [] if (result.match_ratio, shown) == (1.0, "lea ecx, [eax*8 + wide-24 (OFFSET)]") else [
        f"an index of 3 * 8 before the start gives {result.match_ratio}, {shown}"]
    for case, first in (("another register", times3_ecx), ("a register written since", times3 + clear)):
        result, _ = compared(globals_, first + lea(LIST - 24, 8), first + lea(OURS - 24, 8))
        if result.match_ratio == 1.0:
            failures.append(f"an index of 3 * 8 matches with {case}")
    return failures


def check_inner_element() -> list[str]:
    """An index of an array of arrays from one innermost element before it, a[row][n - 1], shows the same name on both
    sides. An index from two such elements before it, no whole row, keeps its names."""
    globals_ = [(LIST, OURS, "rows", {"recomp_size": 48, "data_type": ROWS}),
                (LIST - 16, None, "block", {"orig_size": 16})]
    result, before = compared(globals_, lea(LIST - 4), lea(OURS - 4))
    found = (before.match_ratio < 1.0, result.match_ratio, first_lines(result)[0])
    wanted = (True, 1.0, "lea ecx, [eax*4 + rows-4 (OFFSET)]")
    failures = [] if found == wanted else [f"an index one inner element before the start gives {found}, not {wanted}"]
    result, _ = compared(globals_, lea(LIST - 8), lea(OURS - 8))
    if result.match_ratio == 1.0:
        failures.append(f"an index two inner elements before the start gives {first_lines(result)}")
    return failures


def call_table(address: int) -> bytes:
    """call dword ptr [eax*8 + ADDRESS]."""
    return b"\xff\x14\xc5" + struct.pack("<I", address)


def check_row_before() -> list[str]:
    """An index of another scale from whole elements before the list shows the same name on both sides, though other
    globals hold the address. An index of the element's scale may start further away than the list is long, also in a
    call through the list. A shorter array in between is not meant. No rename for a part of an element, for more
    elements than the list has, with another distance or scale in our build, or where the game has a global that
    starts there."""
    around = [(PAIRS_AT - 0x40, None, "block", {"orig_size": 0x40}), (None, OURS - 0x20, "ours", {"recomp_size": 0x20})]
    globals_ = [(PAIRS_AT, OURS, "pairs", {"recomp_size": 24, "data_type": PAIRS})] + around
    result, before = compared(globals_, lea(PAIRS_AT - 16), lea(OURS - 16))
    found = (before.match_ratio < 1.0, result.match_ratio, first_lines(result))
    wanted = (True, 1.0, ("lea ecx, [eax*4 + pairs-16 (OFFSET)]",) * 2)
    failures = [] if found == wanted else [f"an index two elements before the start gives {found}, not {wanted}"]
    result, _ = compared(globals_, call_table(PAIRS_AT - 32), call_table(OURS - 32))
    if (result.match_ratio, first_lines(result)[0]) != (1.0, "call dword ptr [eax*8 + pairs-32 (OFFSET)]"):
        failures.append(f"a call four elements before the start gives {result.match_ratio}, {first_lines(result)}")
    short = [(PAIRS_AT - 4, OURS + 0x200, "short", {"recomp_size": 4, "data_type": INT1})]
    result, _ = compared(globals_ + short, lea(PAIRS_AT - 16, 2), lea(OURS - 16, 2))
    if (result.match_ratio, first_lines(result)[0]) != (1.0, "lea ecx, [eax*2 + pairs-16 (OFFSET)]"):
        failures.append(f"a shorter array in between gives {result.match_ratio}, {first_lines(result)}")
    starts = [(PAIRS_AT - 16, None, "flag", {"orig_size": 4})]
    for case, extra, orig, recomp in (("a part of an element", [], lea(PAIRS_AT - 12), lea(OURS - 12)),
                                      ("more than the list", [], lea(PAIRS_AT - 32), lea(OURS - 32)),
                                      ("another distance", [], lea(PAIRS_AT - 16), lea(OURS - 8)),
                                      ("another scale", [], lea(PAIRS_AT - 16), lea(OURS - 16, 2)),
                                      ("a global there", starts, lea(PAIRS_AT - 16), lea(OURS - 16))):
        compare, _ = comparator(globals_ + extra, b"", b"")
        renamed = endrefs.renames(compare.db, compare.types, endrefs.operands(orig, ORIG_CODE),
                                  endrefs.operands(recomp, RECOMP_CODE))
        if renamed != ({}, {}):
            failures.append(f"renames gives {renamed} for {case}, not ({{}}, {{}})")
    return failures


def check_field_before() -> list[str]:
    """An index of the element's scale that means one field of the element before the list, pairs[n - 1][1], shows the
    same name on both sides. Not with another scale or another field in our build, nor where the game has a global."""
    globals_ = [(PAIRS_AT, OURS, "pairs", {"recomp_size": 24, "data_type": PAIRS}),
                (PAIRS_AT - 0x40, None, "block", {"orig_size": 0x40})]
    result, before = compared(globals_, lea(PAIRS_AT - 4, 8), lea(OURS - 4, 8))
    found = (before.match_ratio < 1.0, result.match_ratio, first_lines(result))
    wanted = (True, 1.0, ("lea ecx, [eax*8 + pairs-4 (OFFSET)]",) * 2)
    failures = [] if found == wanted else [f"an index of a field before the start gives {found}, not {wanted}"]
    starts = [(PAIRS_AT - 4, None, "flag", {"orig_size": 4})]
    for case, extra, orig, recomp in (("another scale", [], lea(PAIRS_AT - 4), lea(OURS - 4)),
                                      ("another field", [], lea(PAIRS_AT - 4, 8), lea(OURS - 6, 8)),
                                      ("a global there", starts, lea(PAIRS_AT - 4, 8), lea(OURS - 4, 8))):
        result, _ = compared(globals_ + extra, orig, recomp)
        if case != "another scale" and result.match_ratio == 1.0:
            failures.append(f"an index of a field before the start matches with {case}")
        if case == "another scale" and "pairs-4" in first_lines(result)[0]:
            failures.append(f"an index of a field before the start gets a name with {case}")
    return failures


def check_far_operands() -> list[str]:
    """A function that refers to a place inside the list on both sides may also hold addresses far outside it, whole
    elements away: both sides show the same name. Not without the place inside, for a part of an element, with another
    distance in our build, or where the game has a variable."""
    globals_ = arrays() + [(LIST + 0x2000, None, "far", {"orig_size": 4}),
                           (None, OURS - 0x2000, "low", {"recomp_size": 4})]
    inside, ours = immediate(LIST + 8), immediate(OURS + 8)
    failures = []
    for case, orig, recomp, wanted in (
            ("far past the end", inside + immediate(LIST + 0x3000), ours + immediate(OURS + 0x3000), True),
            ("far before the start", inside + lea(LIST - 0x2000), ours + lea(OURS - 0x2000), True),
            ("no place inside", immediate(LIST + 0x3000), immediate(OURS + 0x3000), False),
            ("another place inside", inside + immediate(LIST + 0x3000),
             immediate(OURS + 4) + immediate(OURS + 0x3000), False),
            ("a variable there", inside + immediate(LIST + 0x2000), ours + immediate(OURS + 0x2000), False),
            ("a part of an element", inside + immediate(LIST + 0x3002), ours + immediate(OURS + 0x3002), False),
            ("another distance", inside + immediate(LIST + 0x3000), ours + immediate(OURS + 0x3004), False)):
        result, _ = compared(globals_, orig, recomp)
        if (result.match_ratio == 1.0) != wanted:
            failures.append(f"an address {case} gives {result.match_ratio}, {result.diff.orig_inst[-1][1]}")
    return failures


def check_field_walk() -> list[str]:
    """A pointer that starts at the list plus a field offset ends at the end of the list plus that offset: both
    sides show the same name for the end, though our build has another global there. No rename without the start
    on both sides or with another offset on each side."""
    globals_ = arrays(key=PAIRS) + [(None, OURS + 28, "extra", {"recomp_size": 4})]
    start, end = LIST + 4, LIST + 24 + 4
    result, before = compared(globals_, immediate(start) + cmp(end), immediate(OURS + 4) + cmp(OURS + 28))
    found = (before.match_ratio < 1.0, result.match_ratio, first_lines(result)[1])
    wanted = (True, 1.0, "mov eax, list[0]+4 (OFFSET)")
    failures = [] if found == wanted else [f"a pointer walking a field gives {found}, not {wanted}"]
    compare, _ = comparator(globals_, b"", b"")
    for case, orig, recomp in (("no start in the game", cmp(end), immediate(OURS + 4) + cmp(OURS + 28)),
                               ("no start in our build", immediate(start) + cmp(end), cmp(OURS + 28)),
                               ("another offset on each side", immediate(start) + cmp(end),
                                immediate(OURS + 2) + cmp(OURS + 26))):
        renamed = endrefs.renames(compare.db, compare.types, endrefs.operands(orig, ORIG_CODE),
                                  endrefs.operands(recomp, RECOMP_CODE))
        if renamed != ({}, {}):
            failures.append(f"renames gives {renamed} for {case}, not ({{}}, {{}})")
    return failures


def check_guards() -> list[str]:
    """No rename past a global that is not an array, or past an array whose two sides have other sizes."""
    failures = []
    for case, globals_ in (("an int", arrays(key=INT)), ("sizes 24 and 28", arrays(orig_size=28))):
        compare, _ = comparator(globals_, b"", b"")
        renamed = endrefs.renames(compare.db, compare.types, endrefs.operands(cmp(LIST + 24), ORIG_CODE),
                                  endrefs.operands(cmp(OURS + 24), RECOMP_CODE))
        if renamed != ({}, {}):
            failures.append(f"renames gives {renamed} for {case}, not ({{}}, {{}})")
    return failures


def check_worse() -> list[str]:
    """The names count only when they raise the score. Here our build puts right after the list a global whose address
    the function also takes, so the names fix the compare but break both of those."""
    globals_ = arrays()[:1] + [(LIST + 0x80, OURS + 24, "count", {"recomp_size": 4})]
    result, before = compared(globals_, cmp(LIST + 24) + immediate(LIST + 0x80) * 2,
                              cmp(OURS + 24) + immediate(OURS + 24) * 2)
    found = (before.match_ratio, result.match_ratio)
    return [] if found == (0.75, 0.75) else [f"names that break more than they fix give {found}, not (0.75, 0.75)"]


def check_perfect() -> list[str]:
    """A function that matches is not scanned again."""
    scans = []

    def operands(code: bytes, start: int) -> endrefs.Operands:
        scans.append(start)
        return endrefs.Operands(set(), set())

    with mock.patch.object(endrefs, "operands", operands):
        result, _ = compared(arrays(), load(LIST), load(OURS))
    found = (result.match_ratio, scans)
    return [] if found == (1.0, []) else [f"a matching function gives {found}, not (1.0, [])"]


def run() -> list[str]:
    """Every check of the rename rule, in order: the failures of all."""
    failures = []
    for check in (check_past_end, check_real_neighbour, check_neighbour_and_end, check_other_array,
                  check_before_start, check_made_scale, check_inner_element, check_row_before, check_field_before,
                  check_far_operands, check_field_walk, check_guards, check_worse, check_perfect):
        failures += check()
    return failures
