"""The variable of its own source file for each GLOBAL annotation, for reccmp.

reccmp pairs a GLOBAL annotation with a variable of our build by its name alone,
first come first served in address order. Several source files can each have a
variable of one name: a static each, or the definition that a generated file
adds for an extern. Where our link puts them in another order than the game's,
the pairs cross, and a function that reads such a variable can't match. In SADX,
o_stoper.c's annotation of object_c_info got globals.cpp's object_c_info, so
ObjectStoperL scored 97.56% on code that matches.

match_own_files() first pairs each annotation with the variable of its name in
the object file built from the annotation's file. Only a pair that is the one
choice on both sides counts: a file with two variables of the name, or two
annotations of it, stays with reccmp's pass, which pairs the rest by name as
before.

A static inside a function whose initializer runs at run time is a case of its
own: the compiler lists it, and the flag $S1 that guards it, outside the
function, so our side is no static_var and reccmp leaves the annotation alone.
match_own_files() pairs that annotation the same way, but only with such a
variable. The flag has no line in the source: `// $S1` under its GLOBAL
annotation names it.

reccmp (since 0.1.10) marks a static inside a function of our build as
static_var with its parent_function, and pairs it only with a game entity that
has the same marks, which a src/library.csv row can't carry. So the runtime
library's statics, such as outmsg in _NMSG_WRITE, stay unpaired, and an operand
inside one gets a name on our side only: _NMSG_WRITE scored 98.65%.
match_lone_statics() runs after reccmp's pass and pairs each unpaired
library.csv global with the one unpaired static of its name, where no other
unpaired global has that name. A GLOBAL annotation in a source file is left
out: its file's variable or reccmp's pass pairs it. One in a header is not: an
inline function that the compiler always expands has no annotation of its own,
so reccmp can't tell whose static it is.

reccmp finds the function of an annotation by its source file and line. It takes
a library's source for one of ours where the ends of their paths agree, and the
runtime library has a crt/src/input.c. So PadReadOffP in SADX's src/input.c got
no function, as one of the runtime library starts in the same lines. OwnLines
takes the lines of the project's own files only.

install() makes each Compare made after it use OwnLines, mark what
match_own_files() needs, run it before reccmp's pass and match_lone_statics()
after it.
mark_objects() gives each variable of our build the source of its object file,
from the section contributions and module list of our PDB. mark_files() gives
each annotation its file.

Needs reccmp, so it runs in .venv.
"""

from pathlib import Path, PureWindowsPath

from reccmp.compare import core
from reccmp.compare.lines import LinesDb
from reccmp.parser import DecompCodebase
from reccmp.types import EntityType, ImageId

import pe
from project import ROOT

CMAKE_FOLDER = "CMakeFiles"  # CMake builds each object in CMakeFiles/<target>.dir, at its source's path


class ModulesCvdump(core.Cvdump):
    """reccmp's Cvdump, which also reads the module list: section contributions name their object file by number."""

    def run(self):
        self.modules()
        return super().run()


class OwnLines(LinesDb):
    """reccmp's line table, with the lines of the files in FOLDER only."""

    def __init__(self, folder: Path = ROOT) -> None:
        super().__init__()
        self.folder = PureWindowsPath(folder)

    def add_lines(self, foreign_path, lines_iter) -> None:
        if PureWindowsPath(foreign_path).is_relative_to(self.folder):
            super().add_lines(foreign_path, lines_iter)


def object_source(obj: str) -> str | None:
    """The path of the source file that CMake built the object file OBJ from, relative to the source folder. None for
    an object file that CMake did not build, such as a library's."""
    parts = obj.replace("\\", "/").split("/")
    if CMAKE_FOLDER not in parts:
        return None
    return "/".join(parts[parts.index(CMAKE_FOLDER) + 2:]).removesuffix(".obj")


def is_variable(entity) -> bool:
    """Whether reccmp's variable pass takes ENTITY of our build: it has a name, and no type or the data type."""
    return bool(entity.get("name")) and (not entity.get("type") or entity.get("type") == EntityType.DATA)


def is_named_data(entity) -> bool:
    """Whether ENTITY of the game is a variable with a name."""
    return entity.get("type") == EntityType.DATA and bool(entity.get("name"))


def is_annotation(entity) -> bool:
    """Whether reccmp's variable pass takes ENTITY of the game: a variable with a name, not a function's static."""
    return is_named_data(entity) and not entity.get("static_var")


def mark_objects(db, parser, image) -> None:
    """Give each variable of our build in DB the source of the object file that holds it, as object_source, from the
    section contributions and modules that PARSER read. IMAGE is our image."""
    sources = {module.id: object_source(module.obj) for module in parser.modules}
    spans = sorted((image.get_abs_addr(ref.section, ref.offset), ref.size, ref.module) for ref in parser.sizerefs)
    ranges = [(start, start + size) for start, size, _ in spans]
    with db.batch() as batch:
        for entity in db.all(ImageId.RECOMP):
            if not is_variable(entity):
                continue
            index = pe.range_index(ranges, entity.recomp_addr)
            source = None if index is None else sources[spans[index][2]]
            if source:
                batch.set(ImageId.RECOMP, entity.recomp_addr, object_source=source)


def mark_files(db, variables) -> None:
    """Give the game's entity in DB of each of VARIABLES, GLOBAL annotations that reccmp parsed, its file as
    annotation_file."""
    with db.batch() as batch:
        for variable in variables:
            batch.set(ImageId.ORIG, variable.offset, annotation_file=Path(variable.filename).as_posix())


def match_own_files(db) -> None:
    """Pair each unmatched GLOBAL annotation in DB with the one unmatched variable of its name whose object file was
    built from the annotation's file, where no other annotation of that file and name has it. The annotation of a
    function's static takes no static of another function."""
    sources = {}
    for entity in db.unmatched(ImageId.RECOMP):
        source = entity.get("object_source")
        if source and is_variable(entity):
            sources.setdefault(entity.get("name"), []).append(
                (source, entity.recomp_addr, bool(entity.get("static_var"))))
    claims = {}
    for entity in db.unmatched(ImageId.ORIG):
        file = entity.get("annotation_file")
        if not file or not is_named_data(entity):
            continue
        own = [address for source, address, static in sources.get(entity.get("name"), [])
               if file.endswith("/" + source) and not (static and entity.get("static_var"))]
        if len(own) == 1:
            claims.setdefault(own[0], []).append(entity.orig_addr)
    with db.batch() as batch:
        for address, annotations in claims.items():
            if len(annotations) == 1:
                batch.match(annotations[0], address)


def match_lone_statics(db) -> None:
    """Pair each unmatched game variable in DB that is a library.csv row or a GLOBAL annotation in a header, and no
    annotated function's static, with the one unmatched function static of our build of its name, where no other such
    variable has the name."""
    statics = {}
    for entity in db.unmatched(ImageId.RECOMP):
        if entity.get("static_var") and entity.get("name"):
            statics.setdefault(entity.get("name"), []).append(entity.recomp_addr)
    rows = {}
    for entity in db.unmatched(ImageId.ORIG):
        file = entity.get("annotation_file")
        if is_annotation(entity) and (not file or file.endswith(".h")):
            rows.setdefault(entity.get("name"), []).append(entity.orig_addr)
    with db.batch() as batch:
        for name, addresses in rows.items():
            ours = statics.get(name, [])
            if len(addresses) == 1 and len(ours) == 1:
                batch.match(addresses[0], ours[0])


def install() -> None:
    """Mark what match_own_files() needs and run it before reccmp's variable pass, and match_lone_statics() after
    it, in each Compare made from now on. Installing it again changes nothing."""
    by_name = core.match_variables
    if getattr(by_name, "varfiles", False):
        return
    load_cvdump, load_markers = core.load_cvdump, core.load_markers

    def then_mark_objects(cvdump_analysis, db, recomp_bin):
        load_cvdump(cvdump_analysis, db, recomp_bin)
        mark_objects(db, cvdump_analysis.parser, recomp_bin)

    def then_mark_files(code_files, lines_db, orig_bin, target_id, db, encoding, project_aliases, report):
        load_markers(code_files, lines_db, orig_bin, target_id, db, encoding, project_aliases, report)
        codebase = DecompCodebase(code_files, target_id, aliases=project_aliases)
        codebase.prune_invalid_addrs(orig_bin.is_valid_vaddr)  # as load_markers does: the annotations it kept
        codebase.prune_reused_addrs()
        mark_files(db, codebase.iter_variables())

    def own_files_then_by_name(db, report):
        match_own_files(db)
        by_name(db, report)
        match_lone_statics(db)

    own_files_then_by_name.varfiles = True
    core.Cvdump = ModulesCvdump
    core.LinesDb = OwnLines
    core.load_cvdump = then_mark_objects
    core.load_markers = then_mark_files
    core.match_variables = own_files_then_by_name
