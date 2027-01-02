"""Tests of tools/varfiles.py: which variable of our build a GLOBAL annotation pairs with.

run() returns the failures as "<helper> gives <found> for <input>, not <wanted>". Each check builds a small reccmp
database by hand.
"""

from pathlib import Path, PureWindowsPath
from types import SimpleNamespace

from reccmp.compare.db import EntityDb
from reccmp.compare.match_msvc import match_variables
from reccmp.cvdump.parser import ModuleEntry, SizeRefEntry
from reccmp.types import EntityType, ImageId

import varfiles
from foldtests import failure

SOURCES = "D:/game/"  # the source folder
OBJECTS = "D:/game/build/CMakeFiles/game.dir/"  # where CMake builds the objects of SOURCES
SECTION = 0x403000  # where the one section of FakeImage starts


class FakeImage:
    """Our image, with one section at SECTION."""

    def get_abs_addr(self, section: int, offset: int) -> int:
        return SECTION + offset


def check_object_source() -> list[str]:
    """An object file that CMake built gives its source, a library's gives None."""
    cases = {"D:\\game\\build\\CMakeFiles\\game.dir\\src\\stage\\o_door.c.obj": "src/stage/o_door.c",
             OBJECTS + "src/globals.cpp.obj": "src/globals.cpp",
             "C:\\crt\\mt_obj\\fopen.obj": None}
    failures = []
    for obj, wanted in cases.items():
        found = varfiles.object_source(obj)
        if found != wanted:
            failures.append(failure("object_source", found, obj, wanted))
    return failures


def check_mark_objects() -> list[str]:
    """A variable gets the source of the object that holds it. A library's variable, one outside every object and a
    function get none."""
    parser = SimpleNamespace(
        modules=[ModuleEntry(1, "", OBJECTS + "src/a.c.obj"), ModuleEntry(2, "", OBJECTS + "src/b.c.obj"),
                 ModuleEntry(3, "LIBCMT.lib", "C:/crt/fopen.obj")],
        sizerefs=[SizeRefEntry(1, 3, 0x100, 0x20), SizeRefEntry(2, 3, 0x120, 0x10), SizeRefEntry(3, 3, 0x200, 8)])
    db = EntityDb()
    db.bulk_insert(ImageId.RECOMP, [(SECTION + 0x104, {"type": EntityType.DATA, "name": "door_info"}),
                                    (SECTION + 0x124, {"name": "door_info"}),
                                    (SECTION + 0x204, {"type": EntityType.DATA, "name": "_iob"}),
                                    (SECTION + 0x300, {"type": EntityType.DATA, "name": "late"}),
                                    (SECTION + 0x100, {"type": EntityType.FUNCTION, "name": "DoorMain"})])
    varfiles.mark_objects(db, parser, FakeImage())
    found = {entity.recomp_addr: entity.get("object_source") for entity in db.all(ImageId.RECOMP)
             if entity.get("object_source")}
    wanted = {SECTION + 0x104: "src/a.c", SECTION + 0x124: "src/b.c"}
    given = "two objects, a library, a gap and a function"
    return [] if found == wanted else [failure("mark_objects", found, given, wanted)]


def check_mark_files() -> list[str]:
    """An annotation's entity gets its file."""
    db = EntityDb()
    db.bulk_insert(ImageId.ORIG, [(0x800100, {"type": EntityType.DATA, "name": "door_info"})])
    variables = [SimpleNamespace(offset=0x800100, filename=Path(SOURCES + "src/a.c"))]
    varfiles.mark_files(db, variables)
    found = db.get(ImageId.ORIG, 0x800100).get("annotation_file")
    wanted = SOURCES + "src/a.c"
    return [] if found == wanted else [failure("mark_files", found, variables, wanted)]


def pairs(annotations: list[tuple[int, str]], variables: list[tuple[int, str]]) -> dict[int, int]:
    """The pairs, game address: our address, that match_own_files() and then reccmp's pass make of ANNOTATIONS, (game
    address, file), and VARIABLES, (our address, source), all of one name."""
    db = EntityDb()
    db.bulk_insert(ImageId.ORIG, [(address, {"type": EntityType.DATA, "name": "info",
                                             "annotation_file": SOURCES + file}) for address, file in annotations])
    db.bulk_insert(ImageId.RECOMP, [(address, {"type": EntityType.DATA, "name": "info", "object_source": source})
                                    for address, source in variables])
    varfiles.match_own_files(db)
    match_variables(db)
    return {match.orig_addr: match.recomp_addr for match in db.get_matches()}


def check_match_own_files() -> list[str]:
    """Each annotation pairs with its own file's variable, though the files' address order crosses. An annotation
    whose file has no variable of the name, or a file with two variables or two annotations of it, pairs by name."""
    cases = {
        "crossed files": ([(0x800100, "src/b.c"), (0x800200, "src/a.c")],
                          [(0x403104, "src/a.c"), (0x403124, "src/b.c")],
                          {0x800100: 0x403124, 0x800200: 0x403104}),
        "a header's annotation": ([(0x800100, "src/info.h")],
                                  [(0x403104, "src/a.c")],
                                  {0x800100: 0x403104}),
        "two variables in a file": ([(0x800100, "src/b.c"), (0x800200, "src/a.c")],
                                    [(0x403104, "src/a.c"), (0x403124, "src/a.c")],
                                    {0x800100: 0x403104, 0x800200: 0x403124}),
        "two annotations in a file": ([(0x800100, "src/a.c"), (0x800200, "src/a.c")],
                                      [(0x403104, "src/b.c"), (0x403124, "src/a.c")],
                                      {0x800100: 0x403104, 0x800200: 0x403124}),
    }
    failures = []
    for case, (annotations, variables, wanted) in cases.items():
        found = pairs(annotations, variables)
        if found != wanted:
            failures.append(failure("match_own_files", found, case, wanted))
    return failures


def check_match_run_time_statics() -> list[str]:
    """The annotation of a function's static pairs with its file's variable that the compiler lists outside the
    function, not with a static of another function nor with another file's variable."""
    static = {"type": EntityType.DATA, "static_var": True}
    db = EntityDb()
    db.bulk_insert(ImageId.ORIG, [(0x800100 + i * 0x100, {**static, "name": name,
                                                           "annotation_file": SOURCES + "src/a.c"})
                                  for i, name in enumerate(("custom", "table", "count"))])
    db.bulk_insert(ImageId.RECOMP, [(0x403100, {"type": EntityType.DATA, "name": "custom", "object_source": "src/a.c"}),
                                    (0x403200, {**static, "name": "table", "object_source": "src/a.c"}),
                                    (0x403300, {"type": EntityType.DATA, "name": "count", "object_source": "src/b.c"})])
    varfiles.match_own_files(db)
    found, wanted = {match.orig_addr: match.recomp_addr for match in db.get_matches()}, {0x800100: 0x403100}
    given = "a static set at run time, a static of another function and another file's variable"
    return [] if found == wanted else [failure("match_own_files", found, given, wanted)]


def check_match_lone_statics() -> list[str]:
    """A library.csv row and a GLOBAL annotation in a header each pair with the one function static of their name. A
    name that two rows or two statics share, a GLOBAL annotation in a source file and a variable that is no function
    static stay unpaired, and a pair stays as it was."""
    db = EntityDb()
    db.bulk_insert(ImageId.ORIG, [(0x800100, {"type": EntityType.DATA, "name": "outmsg"}),
                                  (0x800200, {"type": EntityType.DATA, "name": "first_time"}),
                                  (0x800300, {"type": EntityType.DATA, "name": "first_time"}),
                                  (0x800400, {"type": EntityType.DATA, "name": "flag",
                                              "annotation_file": SOURCES + "src/a.c"}),
                                  (0x800500, {"type": EntityType.DATA, "name": "_iob"}),
                                  (0x800600, {"type": EntityType.DATA, "name": "nomem"}),
                                  (0x800700, {"type": EntityType.DATA, "name": "_names"}),
                                  (0x800800, {"type": EntityType.DATA, "name": "settings",
                                              "annotation_file": SOURCES + "src/settings.h"})])
    static = {"type": EntityType.DATA, "static_var": True}
    db.bulk_insert(ImageId.RECOMP, [(0x403100, {**static, "name": "outmsg"}),
                                    (0x403200, {**static, "name": "first_time"}),
                                    (0x403300, {**static, "name": "flag"}),
                                    (0x403400, {"type": EntityType.DATA, "name": "_iob"}),
                                    (0x403500, {**static, "name": "nomem"}),
                                    (0x403600, {**static, "name": "nomem"}),
                                    (0x403700, {**static, "name": "_names"}),
                                    (0x403800, {**static, "name": "_names"}),
                                    (0x403900, {**static, "name": "settings"})])
    with db.batch() as batch:
        batch.match(0x800700, 0x403800)
    varfiles.match_lone_statics(db)
    found = {match.orig_addr: match.recomp_addr for match in db.get_matches()}
    wanted = {0x800100: 0x403100, 0x800700: 0x403800, 0x800800: 0x403900}
    given = "a row, a name of two rows, two annotations, no static, a name of two statics and a pair"
    return [] if found == wanted else [failure("match_lone_statics", found, given, wanted)]


def check_own_lines() -> list[str]:
    """A source of the runtime library that ends in the path of one of ours gives our file no lines."""
    ours = PureWindowsPath(SOURCES + "src/input.c")
    lines = varfiles.OwnLines(SOURCES)
    lines.add_local_paths([ours])
    lines.add_line(PureWindowsPath("d:\\GAME\\src\\input.c"), 162, 0x401000)
    lines.add_line(PureWindowsPath("f:\\dd\\vctools\\crt_bld\\self_x86\\crt\\src\\input.c"), 172, 0x402000)
    found = list(lines.search_line(ours, 160, 175))
    return [] if found == [0x401000] else [failure("OwnLines", found, "two files input.c", [0x401000])]


def run() -> list[str]:
    """Every check of the variable pairing, in order: the failures of all."""
    failures = []
    for check in (check_object_source, check_mark_objects, check_mark_files, check_match_own_files,
                  check_match_run_time_statics, check_match_lone_statics, check_own_lines):
        failures += check()
    return failures
