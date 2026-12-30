"""The exception data of a C++ function that Visual C++ compiled for x86.

A function with a try block or an object to destroy starts with push -1; push HANDLER. The compiler makes one
handler for each such function: it checks the security cookies, loads the address of the function's FuncInfo and jumps
to ___CxxFrameHandler3. The FuncInfo in read-only data lists the unwind steps and the try blocks with their catch
blocks. Two functions with the same code still have a handler and a FuncInfo each.
"""

import re
import struct

from reccmp.compare.asm.parse import ParseAsm

HANDLER_START = (b"\xb8", b"\x8b\x54\x24\x08")  # mov eax, offset FuncInfo; or mov edx, [esp + 8] for cookie checks
HANDLER_END = re.compile(rb"\xb8(.{4})\xe9(.{4})", re.DOTALL)  # mov eax, offset FuncInfo; jmp
HANDLER_LENGTH = 64  # bytes enough for a handler that checks two security cookies
FUNCINFO_MAGIC = (0x19930520, 0x19930521, 0x19930522)  # as reccmp lists them for Visual C++ 6 to 8; 2010 uses the last


def inside(address: int, ranges: list[range]) -> bool:
    return any(address in span for span in ranges)


def handler_tail(image, address: int, code: list[range], const: list[range]) -> re.Match | None:
    """The end of the exception handler that starts at ADDRESS, as HANDLER_END finds it, or None where none starts.
    CODE and CONST: the image's code and read-only data."""
    span = next((span for span in code if address in span), None)
    if span is None:
        return None
    handler = image.read(address, min(HANDLER_LENGTH, span.stop - address))
    tail = HANDLER_END.search(handler)
    if not handler.startswith(HANDLER_START) or tail is None:
        return None
    funcinfo = int.from_bytes(tail[1], "little")
    if not inside(funcinfo, const) or int.from_bytes(image.read(funcinfo, 4), "little") not in FUNCINFO_MAGIC:
        return None
    return tail


def record(image, address: int, place) -> str | None:
    """What the exception handler at ADDRESS does, as text without its own address and its FuncInfo's: two functions
    with the same code and the same text have the same exception handling. PLACE writes an address, as
    reccmp's ParseAsm calls it. None where no handler starts at ADDRESS, and for one with an unwind step that runs code:
    that code has an address of its own."""
    tail = handler_tail(image, address, [region.range for region in image.get_code_regions()],
                        [region.range for region in image.get_const_regions()])
    if tail is None:
        return None

    def words(start: int, count: int) -> tuple[int, ...]:
        return struct.unpack(f"<{count}I", image.read(start, 4 * count)) if count else ()

    magic, states, unwind_map, tries, try_map, _, _, types, flags = words(int.from_bytes(tail[1], "little"), 9)
    unwind = words(unwind_map, 2 * states)
    if any(unwind[1::2]):
        return None
    blocks = []
    for index in range(tries):
        low, high, catch_high, catches, handlers = words(try_map + 20 * index, 5)
        caught = [words(handlers + 16 * number, 4) for number in range(catches)]
        blocks.append((low, high, catch_high, [(kind, caught_type and place(caught_type), local, place(catch))
                                               for kind, caught_type, local, catch in caught]))
    parser = ParseAsm(addr_test=lambda value, operand: True, name_lookup=place)
    checks = [text for _, text in parser.parse_asm(image.read(address, tail.start()), address)]
    runtime = address + tail.end() + int.from_bytes(tail[2], "little", signed=True)
    return repr((checks, place(runtime & 0xffffffff), magic, unwind[::2], blocks, types and place(types), flags))
