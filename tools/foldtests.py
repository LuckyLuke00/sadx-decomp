"""Tests of tools/folds.py: which copies of a function alias_folds() names after the copy the game kept.

run() returns the failures as "<helper> gives <found> for <input>, not <wanted>". Each check builds a small reccmp
database by hand, with the code of each function at its address in a FakeImage.
"""

import collections
import struct

from reccmp.compare.db import EntityDb
from reccmp.formats.image import ImageRegion
from reccmp.types import EntityType, ImageId

import folds

ORIGINAL = 0x10000000  # the game's addresses only need to differ from ours
DATA = 0x404000  # a global that the code reads
CALLEE = 0x405000  # a function that the code calls


class FakeImage:
    """Our image: the code of each function or the bytes of each constant at its address. READ_ONLY: the addresses of
    the constants in read-only data. HANDLERS: the addresses of the exception handlers."""

    def __init__(self, code: dict[int, bytes], read_only: tuple[int, ...] = (), handlers: tuple[int, ...] = ()):
        self.code = code
        self.read_only = read_only
        self.handlers = handlers

    def get_code_regions(self) -> list[ImageRegion]:
        return [ImageRegion(address, self.code[address]) for address in self.handlers]

    def get_const_regions(self) -> list[ImageRegion]:
        return [ImageRegion(address, self.code[address]) for address in self.read_only]

    def read(self, address: int, size: int) -> bytes:
        return self.code[address][:size]


def failure(helper: str, found, given, wanted) -> str:
    return f"{helper} gives {found!r} for {given!r}, not {wanted!r}"


def call(at: int, target: int) -> bytes:
    """call TARGET, at address AT."""
    return b"\xe8" + struct.pack("<i", target - (at + 5))


def calls(start: int, target: int) -> bytes:
    """A function at START that loads its own address, calls TARGET and returns."""
    return b"\xb8" + struct.pack("<I", start) + call(start + 5, target) + b"\xc3"


def reads(address: int) -> bytes:
    """A function that loads the global at ADDRESS and returns."""
    return b"\xa1" + struct.pack("<I", address) + b"\xc3"


def database(functions: list[tuple[int, str, bytes, bool, str | None]]) -> tuple[EntityDb, FakeImage]:
    """A database and our image with each function of FUNCTIONS: (our address, name, code, matched, symbol).
    A matched function gets the computed name that reccmp numbers the functions of a name with, in their order."""
    db = EntityDb()
    db.bulk_insert(ImageId.RECOMP, [(address, {"type": EntityType.FUNCTION, "name": name, "recomp_size": len(code),
                                               "symbol": symbol}) for address, name, code, _, symbol in functions])
    matched = [address for address, _, _, is_matched, _ in functions if is_matched]
    db.bulk_insert(ImageId.ORIG, [(ORIGINAL + address, {"type": EntityType.FUNCTION}) for address in matched])
    db.bulk_match([(ORIGINAL + address, address) for address in matched])
    numbers = collections.Counter()
    with db.batch() as batch:
        for address, name, _, is_matched, _ in functions:
            if is_matched:
                numbers[name] += 1
                batch.set(ImageId.RECOMP, address, computed_name=f"{name}({numbers[name]})")
    return db, FakeImage({address: code for address, _, code, _, _ in functions})


def names(db: EntityDb) -> dict[int, str]:
    return {entity.recomp_addr: entity.best_name() for entity in db.all(ImageId.RECOMP)}


def check_copy() -> list[str]:
    """A static copy with the same name and code folds, though its own address and its call's displacement differ."""
    given = [(0x401000, "Scroll", calls(0x401000, CALLEE), True, None),
             (0x402000, "Scroll", calls(0x402000, CALLEE), False, None)]
    db, image = database(given)
    found = (folds.alias_folds(db, image), names(db)[0x402000])
    wanted = ({0x402000: 0x401000}, "Scroll(1)")
    return [] if found == wanted else [failure("alias_folds", found, given, wanted)]


def check_same_code() -> list[str]:
    """Of two matched functions of its name, a copy folds into the one with its code."""
    given = [(0x401000, "Read", reads(DATA), True, None),
             (0x401100, "Read", reads(DATA + 4), True, None),
             (0x402000, "Read", reads(DATA + 4), False, None)]
    db, image = database(given)
    found = (folds.alias_folds(db, image), names(db)[0x402000])
    wanted = ({0x402000: 0x401100}, "Read(2)")
    return [] if found == wanted else [failure("alias_folds", found, given, wanted)]


LIST_A = ("std::list<A,std::allocator<A> >::clear", "?clear@?$list@UA@@V?$allocator@UA@@@std@@@std@@QAEXXZ")
LIST_B = ("std::list<B,std::allocator<B> >::clear", "?clear@?$list@UB@@V?$allocator@UB@@@std@@@std@@QAEXXZ")
LIST_C = ("std::list<C,std::allocator<C> >::clear", "?clear@?$list@UC@@V?$allocator@UC@@@std@@@std@@QAEXXZ")
VECTOR_B = ("std::vector<B,std::allocator<B> >::clear", "?clear@?$vector@UB@@V?$allocator@UB@@@std@@@std@@QAEXXZ")


def check_template() -> list[str]:
    """An instance of a template folds into the matched instance of that template with its code."""
    given = [(0x401000, LIST_A[0], calls(0x401000, CALLEE), True, LIST_A[1]),
             (0x401100, LIST_C[0], reads(DATA), True, LIST_C[1]),
             (0x402000, LIST_B[0], calls(0x402000, CALLEE), False, LIST_B[1])]
    db, image = database(given)
    found = (folds.alias_folds(db, image), names(db)[0x402000])
    wanted = ({0x402000: 0x401000}, f"{LIST_A[0]}(1)")
    return [] if found == wanted else [failure("alias_folds", found, given, wanted)]


def check_not_folded() -> list[str]:
    """No copy folds that reads another global, is a global function, has another name or is the same code as two
    matched functions of its name. No instance of a template folds into another template, into other code or into
    one of two matched instances with its code."""
    cases = {
        "another template": [(0x401000, LIST_A[0], calls(0x401000, CALLEE), True, LIST_A[1]),
                             (0x402000, VECTOR_B[0], calls(0x402000, CALLEE), False, VECTOR_B[1])],
        "a template with other code": [(0x401000, LIST_A[0], reads(DATA), True, LIST_A[1]),
                                       (0x402000, LIST_B[0], reads(DATA + 4), False, LIST_B[1])],
        "two matched instances": [(0x401000, LIST_A[0], calls(0x401000, CALLEE), True, LIST_A[1]),
                                  (0x401100, LIST_C[0], calls(0x401100, CALLEE), True, LIST_C[1]),
                                  (0x402000, LIST_B[0], calls(0x402000, CALLEE), False, LIST_B[1])],
        "another global": [(0x401000, "Read", reads(DATA), True, None),
                           (0x402000, "Read", reads(DATA + 4), False, None)],
        "a global function": [(0x401000, "Scroll", calls(0x401000, CALLEE), True, None),
                              (0x402000, "Scroll", calls(0x402000, CALLEE), False, "?Scroll@@YAXXZ")],
        "another name": [(0x401000, "Scroll", calls(0x401000, CALLEE), True, None),
                         (0x402000, "Other", calls(0x402000, CALLEE), False, None)],
        "two matched": [(0x401000, "Scroll", calls(0x401000, CALLEE), True, None),
                        (0x401100, "Scroll", calls(0x401100, CALLEE), True, None),
                        (0x402000, "Scroll", calls(0x402000, CALLEE), False, None)],
    }
    failures = []
    for case, given in cases.items():
        db, image = database(given)
        found = folds.alias_folds(db, image)
        if found:
            failures.append(failure("alias_folds", found, case, {}))
    return failures


def check_chain() -> list[str]:
    """A copy that calls a copy folds once the copy it calls folds, though it comes first."""
    given = [(0x401000, "Outer", calls(0x401000, 0x401100), True, None),
             (0x401100, "Inner", calls(0x401100, CALLEE), True, None),
             (0x402000, "Outer", calls(0x402000, 0x402100), False, None),
             (0x402100, "Inner", calls(0x402100, CALLEE), False, None)]
    db, image = database(given)
    found = folds.alias_folds(db, image)
    wanted = {0x402000: 0x401000, 0x402100: 0x401100}
    return [] if found == wanted else [failure("alias_folds", found, "a copy of Outer that calls a copy of Inner",
                                               wanted)]


def with_handler(start: int, handler: int, funcinfo: int, catch: int, unwind_code: int = 0) -> dict[int, bytes]:
    """The function at START that pushes its exception HANDLER, that handler, and its FUNCINFO with one try block, whose
    catch (...) is at offset CATCH of the function. UNWIND_CODE: the code of the first unwind step."""
    unwind, tries, catches = funcinfo + 0x24, funcinfo + 0x34, funcinfo + 0x48
    data = (struct.pack("<9I", 0x19930522, 2, unwind, 1, tries, 0, 0, 0, 1)
            + struct.pack("<4I", 0xffffffff, unwind_code, 0xffffffff, 0)
            + struct.pack("<5I", 0, 0, 1, 1, catches)
            + struct.pack("<4I", 0x40, 0, 0, start + catch))
    return {start: b"\x68" + struct.pack("<I", handler) + b"\xc3",
            handler: b"\xb8" + struct.pack("<I", funcinfo) + b"\xe9" + struct.pack("<i", CALLEE - (handler + 10)),
            **{part: data[part - funcinfo:] for part in (funcinfo, unwind, tries, catches)}}


def check_exception_handler() -> list[str]:
    """A copy whose exception handler does the same as the kept function's folds. One whose catch block is elsewhere in
    the function, or whose unwind step runs code, does not."""
    kept = with_handler(0x401000, 0x403000, 0x406000, 4)
    cases = {"the same handler": (with_handler(0x402000, 0x403100, 0x407000, 4), {0x402000: 0x401000}),
             "another catch block": (with_handler(0x402000, 0x403100, 0x407000, 5), {}),
             "an unwind step with code": (with_handler(0x402000, 0x403100, 0x407000, 4, CALLEE), {})}
    failures = []
    for case, (copy, wanted) in cases.items():
        db, _ = database([(0x401000, "Reserve", kept[0x401000], True, None),
                          (0x402000, "Reserve", copy[0x402000], False, None)])
        parts = kept | copy
        image = FakeImage(parts, tuple(part for part in parts if part >= 0x406000), (0x403000, 0x403100))
        found = folds.alias_folds(db, image)
        if found != wanted:
            failures.append(failure("alias_folds", found, case, wanted))
    return failures


EMPTY_HELPER = ("std::_Destroy<A>", "??$_Destroy@UA@@@std@@YAXPAUA@@@Z")


def check_listed() -> list[str]:
    """A listed copy folds into the function at its row's game address, though the names differ and another matched
    function has the same code. A listed copy with other code does not fold, and not_folded() names it. A row whose
    copy the image lacks is no problem."""
    listed = {EMPTY_HELPER[1]: [ORIGINAL + 0x401100], "?Gone@@YAXXZ": [ORIGINAL + 0x401000]}
    failures = []
    for case, copy_code, wanted in (("the same code", reads(DATA), ({0x402000: 0x401100}, "FUN_00401100(1)", [])),
                                    ("other code", reads(DATA + 4), ({}, EMPTY_HELPER[0], [EMPTY_HELPER[1]]))):
        db, image = database([(0x401000, "FUN_00401000", reads(DATA), True, "?FUN_00401000@@YAXXZ"),
                              (0x401100, "FUN_00401100", reads(DATA), True, "?FUN_00401100@@YAXXZ"),
                              (0x402000, EMPTY_HELPER[0], copy_code, False, EMPTY_HELPER[1])])
        folded = folds.alias_folds(db, image, listed)
        found = (folded, names(db)[0x402000], folds.not_folded(db, listed, folded))
        if found != wanted:
            failures.append(failure("alias_folds", found, f"a listed copy with {case}", wanted))
    return failures


def check_listed_static() -> list[str]:
    """A static copy is listed by its name. With the same code it folds into its row's function, though the names
    differ and a matched function of its own name has the same code. With other code it does not fold, and
    not_folded() names it. A global function whose name is a listed name does not fold."""
    listed = {"KasyaDestruct": [ORIGINAL + 0x401100]}
    kept = [(0x401000, "KasyaDestruct", reads(DATA), True, None),
            (0x401100, "DeadJumpdai", reads(DATA), True, None)]
    cases = (("a static copy with the same code", reads(DATA), None,
              ({0x402000: 0x401100}, "DeadJumpdai(1)", [])),
             ("a static copy with other code", reads(DATA + 4), None, ({}, "KasyaDestruct", ["KasyaDestruct"])),
             ("a global copy", reads(DATA), "?KasyaDestruct@@YAXPAUtask@@@Z", ({}, "KasyaDestruct", [])))
    failures = []
    for case, copy_code, symbol, wanted in cases:
        db, image = database([*kept, (0x402000, "KasyaDestruct", copy_code, False, symbol)])
        folded = folds.alias_folds(db, image, listed)
        found = (folded, names(db)[0x402000], folds.not_folded(db, listed, folded))
        if found != wanted:
            failures.append(failure("alias_folds", found, case, wanted))
    return failures


def check_listed_twice() -> list[str]:
    """The static copies of one name in two files, each with a row, fold into the one of the rows' functions that is
    the same code. A copy that is the same code as neither, or as both, does not fold, and not_folded() names it."""
    first, second = 0x401000, 0x401100
    listed = {"End": [ORIGINAL + first, ORIGINAL + second]}
    cases = (("its own function each", reads(DATA + 4), {0x402000: first, 0x402100: second}, []),
             ("one of the same code as both", reads(DATA), {}, ["End", "End"]))
    failures = []
    for case, second_code, wanted, left in cases:
        db, image = database([(first, "Die", reads(DATA), True, None), (second, "Term", second_code, True, None),
                              (0x402000, "End", reads(DATA), False, None), (0x402100, "End", second_code, False, None)])
        folded = folds.alias_folds(db, image, listed)
        found = (folded, folds.not_folded(db, listed, folded))
        if found != (wanted, left):
            failures.append(failure("alias_folds", found, f"two rows of one name with {case}", (wanted, left)))
    return failures


def check_listed_stub() -> list[str]:
    """A listed copy whose kept function is a stub folds when it is the same code as the game's own function, whose
    call may go to another address than ours. With other code, or without the game's image, it does not fold."""
    kept, copy = 0x401000, 0x402000
    listed = {"sdServer": [ORIGINAL + kept]}
    given = [(kept, "FUN_10401000", b"\xc3", True, None), (CALLEE, "Callee", b"\xc3", True, None),
             (copy, "sdServer", calls(copy, CALLEE), False, None)]
    game = {"the game's code": calls(ORIGINAL + kept, ORIGINAL + CALLEE),
            "a call to another function": calls(ORIGINAL + kept, ORIGINAL + kept + 0x100),
            "no image of the game": None}
    failures = []
    for case, game_code in game.items():
        db, image = database(given)
        with db.batch() as batch:
            batch.set(ImageId.ORIG, ORIGINAL + kept, stub=True)
        original = None if game_code is None else FakeImage({ORIGINAL + kept: game_code})
        found = folds.alias_folds(db, image, listed, original)
        wanted = {copy: kept} if case == "the game's code" else {}
        if found != wanted:
            failures.append(failure("alias_folds", found, f"a copy of a stub with {case}", wanted))
    return failures


def check_constants() -> list[str]:
    """A listed constant folds into the constant at its row's game address when both are read-only and have the same
    bytes, also under another name. With other bytes, or in data that the game can write, it does not fold, and
    not_folded() names it. A constant without a row does not fold."""
    kept, copy = 0x403000, 0x403010
    zeros, others = bytes(12), bytes([1, *bytes(11)])
    listed = {"speed": [ORIGINAL + kept]}
    cases = (("the same bytes", zeros, (kept, copy), listed, ({copy: kept}, "angle", [])),
             ("other bytes", others, (kept, copy), listed, ({}, "speed", ["speed"])),
             ("a copy that can change", zeros, (kept,), listed, ({}, "speed", ["speed"])),
             ("a kept one that can change", zeros, (copy,), listed, ({}, "speed", ["speed"])),
             ("no row", zeros, (kept, copy), {}, ({}, "speed", [])))
    failures = []
    for case, content, read_only, rows, wanted in cases:
        db = EntityDb()
        db.bulk_insert(ImageId.RECOMP, [(kept, {"type": EntityType.DATA, "name": "angle", "recomp_size": 12}),
                                        (copy, {"type": EntityType.DATA, "name": "speed", "recomp_size": 12})])
        db.bulk_insert(ImageId.ORIG, [(ORIGINAL + kept, {"type": EntityType.DATA})])
        db.bulk_match([(ORIGINAL + kept, kept)])
        folded = folds.alias_constants(db, FakeImage({kept: zeros, copy: content}, read_only), rows)
        found = (folded, names(db)[copy], folds.not_folded(db, rows, folded))
        if found != wanted:
            failures.append(failure("alias_constants", found, f"a constant with {case}", wanted))
    return failures


def run() -> list[str]:
    """Every check of the fold rule, in order: the failures of all."""
    failures = []
    for check in (check_copy, check_same_code, check_template, check_not_folded, check_chain,
                  check_exception_handler, check_listed, check_listed_static, check_listed_twice, check_listed_stub,
                  check_constants):
        failures += check()
    return failures
