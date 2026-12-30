"""A title line above each table inside a function, for reccmp.

A switch can leave a jump table and a data table inside its function. Up to 0.1.11, reccmp put a "Jump table:" or
"Data table:" line above each one, and that line counted toward the score. 0.1.12 has no such lines, so a function
with a table that does not match scores a little lower or higher with the same code: padconfig went from 95.89% to
95.88%. with_titles() puts the lines back, so a score means the same as in the older rows of the history.

install() makes reccmp read each function through with_titles(). Needs reccmp, so it runs in .venv.
"""

from reccmp.compare.asm.instgen import InstructGen, SectionType
from reccmp.compare.asm.parse import ParseAsm

TITLES = {SectionType.ADDR_TAB: "Jump table:", SectionType.DATA_TAB: "Data table:"}
TABLE_ROWS = ("dd ", "db ")  # how reccmp starts a row of a jump table and of a data table


def with_titles(parse):
    """PARSE, reccmp's ParseAsm.parse_asm, with a title line above each table, at the address of its first row."""

    def parse_asm(self, data, start_addr: int):
        addresses, lines = parse(self, data, start_addr)
        if not any(line.startswith(TABLE_ROWS) for line in lines):
            return addresses, lines
        titles = {section.contents[0][0]: TITLES[section.type]
                  for section in InstructGen(bytes(data), start_addr, self.is_32bit).sections
                  if section.type in TITLES and section.contents}
        rows = []
        for address, line in zip(addresses, lines, strict=True):
            if address in titles:
                rows.append((address, titles.pop(address)))
            rows.append((address, line))
        return [address for address, _ in rows], [line for _, line in rows]

    parse_asm.table_titles = True
    return parse_asm


def install() -> None:
    """Make reccmp read each function through with_titles(). Installing it again changes nothing."""
    if not getattr(ParseAsm.parse_asm, "table_titles", False):
        ParseAsm.parse_asm = with_titles(ParseAsm.parse_asm)
