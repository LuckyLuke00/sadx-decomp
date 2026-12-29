"""Tests of tools/constants.py: which constants of the game get a row beside the entities that reccmp knows.

run() returns the failures.
"""

from reccmp.compare.db import EntityDb
from reccmp.types import EntityType, ImageId

import constants

TABLE = 0x402000  # a vtable of two functions, which reccmp takes for four words in our build


def check_free_rows() -> list[str]:
    """A float in the guessed end of a vtable gets its row. A string there gets none, and a float gets none where a
    vtable starts or inside a variable."""
    failures = []
    for case, kind, address, row, wanted in (("a float behind a vtable", EntityType.VTABLE, TABLE + 8, "FLOAT", True),
                                             ("a string behind a vtable", EntityType.VTABLE, TABLE + 8, "STRING", False),
                                             ("a float at a vtable", EntityType.VTABLE, TABLE, "FLOAT", False),
                                             ("a float in a variable", EntityType.DATA, TABLE + 8, "FLOAT", False),
                                             ("a float behind all", EntityType.VTABLE, TABLE + 16, "FLOAT", True)):
        db = EntityDb()
        db.bulk_insert(ImageId.ORIG, [(TABLE, {"type": kind, "name": "table"})])
        db.bulk_insert(ImageId.RECOMP, [(TABLE, {"type": kind, "name": "table", "recomp_size": 16})])
        db.bulk_match([(TABLE, TABLE)])
        rows = [(address, {"type": EntityType[row], "size": 8})]
        found = list(constants.free_rows(db, ImageId.ORIG, rows)) == rows
        if found != wanted:
            failures.append(f"free_rows gives {'a' if found else 'no'} row for {case}")
    return failures


def run() -> list[str]:
    return check_free_rows()
