"""Unit tests for tabletitles.py, run by selftest.py."""

import struct

from reccmp.compare.asm.parse import ParseAsm

import tabletitles

START = 0x1000
JUMPS, BYTES = START + 0x10, START + 0x18
SWITCH = (b"\x0f\xb6\x80" + struct.pack("<I", BYTES)  # movzx eax, byte ptr [eax + BYTES]
          + b"\xff\x24\x85" + struct.pack("<I", JUMPS)  # jmp dword ptr [eax*4 + JUMPS]
          + b"\xc3\xc3" + struct.pack("<II", START + 0xe, START + 0xf) + b"\x00\x01")


def parsed(code: bytes) -> list[tuple[int, str]]:
    """The lines of CODE with their addresses, as reccmp reads it through with_titles."""
    parse = ParseAsm.parse_asm
    if not getattr(parse, "table_titles", False):
        parse = tabletitles.with_titles(parse)
    return list(zip(*parse(ParseAsm(), code, START), strict=True))


def run() -> list[str]:
    failures = []
    expected = [(JUMPS, "Jump table:"), (JUMPS, "dd start + 0xe"), (JUMPS + 4, "dd start + 0xf"),
                (BYTES, "Data table:"), (BYTES, "db 0x0"), (BYTES + 1, "db 0x1")]
    found = parsed(SWITCH)[4:]
    if found != expected:
        failures.append(f"tabletitles: a switch gives {found}, not {expected}")
    if parsed(b"\xc3") != [(START, "ret ")]:
        failures.append(f"tabletitles: a function without a table gives {parsed(bytes([0xc3]))}")
    return failures
