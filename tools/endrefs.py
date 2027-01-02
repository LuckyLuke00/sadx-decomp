"""The operands just past the end of a global array, or whole elements before its start, for reccmp.

A loop over a global array can end on a compare with the address just past the array. An index with count - 1
can fold the - 1 into the address, one element before the array. An index such as (row - 1) * 3 folds a whole row,
three elements before it. reccmp names an address after the global that holds it, and the game and our build put
other globals next to the array. So the same operand gets another name on each side, or none, and the function can't
match.

renaming() gives such an operand the array's name with its offset, on both sides. An operand counts only when both
sides have it at the same place next to the same matched array: past the end as an immediate, before the start as a
scaled index. A scale of the element size takes one element, also of the innermost array: a[row][n - 1] starts one
element of a row before a. `lea ebx, [ecx + ecx*2]` and then ebx*8 is ecx*24, so such an index also counts with the
scale 24. For another scale, the array is the nearest one after the operand that holds the distance as a number of its
elements, and the game has no global that starts at the operand. A scale of the element size may start further away: a
table that starts at type 32 is indexed with type - 32. With that scale, the operand may also mean one field of the
element before the array: pairs[n - 1][1]. When both sides also refer to the same place inside the array, any other
immediate or scaled index whole elements away from it counts: a table of a quarter of a sine wave is read from both
ends, as table[2048 - n] and table[n - 2048]. A pointer that walks one field of each element ends past the
end plus the field offset; that counts when both sides also start the pointer at the array plus the same offset. A
function that matches stays as it is. Any other function is compared again with the names, and the better result
counts.

install() makes reccmp compare each function through renaming(). Needs reccmp and capstone, so it runs in .venv.
"""

import copy
import functools
from collections.abc import Iterator
from typing import NamedTuple

import capstone
from reccmp.compare import functions
from reccmp.compare.asm.parse import ParseAsm
from reccmp.cvdump.cvinfo import CvdumpTypeKey
from reccmp.cvdump.types import TypeKind
from reccmp.types import EntityType, ImageId


MAX_BEFORE = 0x400  # how far before an array row_before looks


class Operands(NamedTuple):
    immediates: set[int]
    indexed: set[tuple[int, int]]  # (address, scale) of each memory operand with an index register; see scales()


class Layout(NamedTuple):
    size: int
    element: int | None  # the size of one element: a row of an array of arrays
    item: int | None  # the size of one element of the innermost array


def multiple(ins) -> tuple[int, int] | None:
    """(register, factor) if INS is a lea that makes a register a multiple of one register, as [ecx + ecx*2] does."""
    if ins.id != capstone.x86.X86_INS_LEA:
        return None
    target, source = ins.operands[0].reg, ins.operands[1].mem
    if source.base != source.index or not source.index or source.disp:
        return None
    return target, source.scale + 1


def scales(mem, factors: dict[int, int]) -> set[int]:
    """The scales of the memory operand MEM: its own, and with the factor its index register was made with."""
    return {mem.scale, mem.scale * factors.get(mem.index, 1)}


@functools.cache
def operands(code: bytes, start: int) -> Operands:
    """The immediates and scaled indexes in CODE at START; the target of a direct call or jump is no immediate. Cached:
    immediates.py reads them again for the same function."""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    found = Operands(set(), set())
    factors: dict[int, int] = {}  # register: the factor of the last multiple() that wrote it
    for ins in md.disasm(code, start):
        branches = ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)
        for op in ins.operands:
            if op.type == capstone.x86.X86_OP_IMM and not branches:
                found.immediates.add(op.imm & 0xFFFFFFFF)
            elif op.type == capstone.x86.X86_OP_MEM and op.mem.index:
                found.indexed.update((op.mem.disp & 0xFFFFFFFF, scale) for scale in scales(op.mem, factors))
        for register in ins.regs_access()[1]:
            factors.pop(register, None)
        if made := multiple(ins):
            factors[made[0]] = made[1]
    return found


def array_layout(entity, types) -> Layout | None:
    """The layout of ENTITY if it is a matched global array whose size both sides agree on, else None."""
    if entity is None or not entity.matched or entity.entity_type != EntityType.DATA or not entity.get("data_type"):
        return None
    size = entity.size(ImageId.RECOMP)
    if not size or entity.size(ImageId.ORIG) not in (None, size):
        return None
    key = CvdumpTypeKey(entity.get("data_type"))
    if types.get(key).kind != TypeKind.ARRAY:
        return None
    item = element = types.get(types.element_type(key))
    while item.kind == TypeKind.ARRAY:
        item = types.get(types.element_type(item.key))
    return Layout(size, element.size, item.size)


def row_before(db, types, value: int, scale: int):
    """The matched array that the index at VALUE with SCALE in the game starts whole elements before, else None: the
    nearest array after VALUE that can be meant. A global that starts at VALUE is what the operand means. With a SCALE
    that is no element, the distance is at most the array, so a smaller array in between is not meant."""
    if db.get(ImageId.ORIG, value) is not None:
        return None
    for before in range(scale, MAX_BEFORE + 1, scale):
        array = db.get(ImageId.ORIG, value + before)
        layout = array_layout(array, types)
        if (layout and layout.element and before % layout.element == 0
                and (layout.element == scale or before <= layout.size)):
            return array
    return None


def field_before(db, types, value: int, scale: int):
    """The matched array of SCALE-byte elements that the index at VALUE in the game means with one field of the element
    before it, else None. A global that starts at VALUE is what the operand means."""
    array = db.get(ImageId.ORIG, value + scale, exact=False)
    layout = array_layout(array, types)
    if (db.get(ImageId.ORIG, value) is None and layout and layout.element == scale
            and 0 < value + scale - array.orig_addr < scale):
        return array
    return None


def far_operands(db, types, orig: Operands, recomp: Operands) -> Iterator[tuple[int, int, str]]:
    """(game address, our address, name) of each operand whole elements outside a matched array that both sides also
    refer to at the same place inside it. A variable of the game that starts there is what the operand means."""
    def offsets(side: Operands, start: int) -> set[tuple[int, int]]:
        """(distance from START, scale) of each operand of SIDE; an immediate has the scale 0."""
        return ({(value - start, 0) for value in side.immediates}
                | {(value - start, scale) for value, scale in side.indexed})

    values = orig.immediates | {value for value, _ in orig.indexed}
    arrays = {array.orig_addr: array for value in values if (array := db.get(ImageId.ORIG, value, exact=False))}
    for array in arrays.values():
        layout = array_layout(array, types)
        if not layout or not layout.item:
            continue
        shared = offsets(orig, array.orig_addr) & offsets(recomp, array.recomp_addr)
        if not any(0 <= offset < layout.size for offset, _ in shared):
            continue
        for offset, scale in shared:
            there = db.get(ImageId.ORIG, array.orig_addr + offset)
            if (not 0 <= offset < layout.size and offset % layout.item == 0
                    and scale in (0, layout.element, layout.item)
                    and (there is None or there.entity_type != EntityType.DATA)):
                yield array.orig_addr + offset, array.recomp_addr + offset, array.match_name(f"{offset:+}")


def renames(db, types, orig: Operands, recomp: Operands) -> tuple[dict[int, str], dict[int, str]]:
    """The names of the operands outside a matched array that mean one of its elements or its end, on each side:
    ({game address: name}, {our address: name}). ORIG and RECOMP are the operands of the function on each side."""
    orig_names, recomp_names = {}, {}
    for value in orig.immediates:
        array = db.get(ImageId.ORIG, value - 1, exact=False)
        layout = array_layout(array, types)
        if layout and array.orig_addr + layout.size == value and array.recomp_addr + layout.size in recomp.immediates:
            orig_names[value] = recomp_names[array.recomp_addr + layout.size] = array.match_name(f"+{layout.size}")
    for value, scale in orig.indexed:
        array = db.get(ImageId.ORIG, value + scale)
        layout = array_layout(array, types)
        if layout and scale in (layout.element, layout.item) and (array.recomp_addr - scale, scale) in recomp.indexed:
            orig_names[value] = recomp_names[array.recomp_addr - scale] = array.match_name(f"-{scale}")
        elif array := row_before(db, types, value, scale):
            before = array.orig_addr - value
            if (array.recomp_addr - before, scale) in recomp.indexed:
                orig_names[value] = recomp_names[array.recomp_addr - before] = array.match_name(f"-{before}")
        elif array := field_before(db, types, value, scale):
            before = array.orig_addr - value
            if (array.recomp_addr - before, scale) in recomp.indexed:
                orig_names[value] = recomp_names[array.recomp_addr - before] = array.match_name(f"-{before}")
    for start in orig.immediates:
        array = db.get(ImageId.ORIG, start, exact=False)
        layout = array_layout(array, types)
        if not layout or not layout.element or array.orig_addr == start:
            continue
        field = start - array.orig_addr  # a pointer that walks the elements at this offset into each
        end = array.orig_addr + layout.size + field
        if (field < layout.element and end in orig.immediates and array.recomp_addr + field in recomp.immediates
                and array.recomp_addr + layout.size + field in recomp.immediates):
            orig_names[end] = recomp_names[array.recomp_addr + layout.size + field] = array.match_name(
                f"+{layout.size + field}")
    for value, ours, name in far_operands(db, types, orig, recomp):
        orig_names[value] = recomp_names[ours] = name
    return orig_names, recomp_names


def code(compare, match) -> tuple[bytes, bytes]:
    """The bytes of MATCH on each side, as reccmp's compare_function reads them."""
    recomp_size = match.size(ImageId.RECOMP)
    orig_size = match.size(ImageId.ORIG)
    if orig_size is None:
        orig_max = match.max_size(ImageId.ORIG)
        orig_size = recomp_size if orig_max is None else min(orig_max, recomp_size)
    return compare.orig_bin.read(match.orig_addr, orig_size), compare.recomp_bin.read(match.recomp_addr, recomp_size)


def with_names(parser: ParseAsm, names: dict[int, str]) -> ParseAsm:
    """A copy of PARSER that takes each address of NAMES for an address and gives it its name there. An operand that
    reads or writes the address itself means the global that is there, so it keeps that global's name."""
    renamed = copy.copy(parser)
    is_address, lookup, replace_pointer = parser.addr_test, parser.name_lookup, renamed.hex_replace_always

    def name_lookup(address: int, exact: bool = False, indirect: bool = False) -> str | None:
        if address in names:
            return names[address]
        return lookup(address, exact=exact, indirect=indirect)

    def pointer(match) -> str:
        address = int(match.group(1), 16)
        return (lookup(address) or match.group(0)) if address in names else replace_pointer(match)

    renamed.addr_test = lambda address, operand: address in names or is_address(address, operand)
    renamed.name_lookup = name_lookup
    renamed.hex_replace_always = pointer
    return renamed


def renaming(compare):
    """COMPARE, reccmp's FunctionComparator.compare_function, compared again with the names of renames() for a
    function that does not match. The second result counts only when it scores higher."""

    def compare_function(self, match):
        result = compare(self, match)
        if result.match_ratio == 1.0:
            return result
        orig_code, recomp_code = code(self, match)
        orig_names, recomp_names = renames(self.db, self.types, operands(orig_code, match.orig_addr),
                                           operands(recomp_code, match.recomp_addr))
        if not orig_names:
            return result
        renamed = copy.copy(self)
        renamed.orig_sanitize = with_names(self.orig_sanitize, orig_names)
        renamed.recomp_sanitize = with_names(self.recomp_sanitize, recomp_names)
        renamed.report = lambda *args: None  # the first compare reported all of it already
        retry = compare(renamed, match)
        return retry if retry.match_ratio > result.match_ratio else result

    compare_function.endrefs = True
    return compare_function


def install() -> None:
    """Make reccmp compare each function through renaming(). Installing it again changes nothing."""
    compare = functions.FunctionComparator.compare_function
    if getattr(compare, "endrefs", False):
        return
    functions.FunctionComparator.compare_function = renaming(compare)
