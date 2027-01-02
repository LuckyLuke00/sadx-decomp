"""The copies of a function or a constant that the game's link folded, for reccmp.

Two source files can each define the same static function. The game's link kept
one copy and sent the other file's calls to it, where its objects were compiled
with /Gy: each function is then a COMDAT, and /OPT:ICF folds identical
COMDATs. With two copies it keeps the later object's. Our link keeps both
(/OPT:NOICF), so the other file's calls go to our second copy. reccmp numbers functions that share a
name, so such a call shows as UVScroll(2) where the game's shows UVScroll(1),
and the caller can't match.

Two instances of one template can be the same code too, as std::list<A>::clear
and std::list<B>::clear. The game's link folded those as well. reccmp knows one
name for the game's copy, so a call to our other instance can't match.

alias_folds() names such a copy after the copy the game kept. A copy qualifies
when it matches no function of the game and is the same code as exactly one
function that does. A static copy must share that function's name. An instance
of a template must share its name but for the template arguments. Same code is
the same size, the same instructions and the same targets, where an address
inside each function counts as its offset from the start. The compiler makes an
exception handler for each function that needs one, so a handler counts as what
it does: see ehdata.record(). A call to a copy that folds counts as a call to
the copy it folds into, so a chain of copies folds too. Only the name changes, so
a call to the copy scores as a call to the kept one, as in the game.

The link also folds functions whose names differ, such as an empty helper of
the standard library and an empty function of the game, or the static
destructors of two files. The names give no rule for those, so data/folds.csv
lists them: `copy`, the decorated name of our copy, or its name for a static
copy, which has no decorated name, `kept`, the game address of the function
that the game's link kept, and `evidence`, the game code that calls the kept
function where the source calls the copy. A listed copy folds into that
function alone, and only when it is the same code. The static copies of one name
in several files can each have a row of their own: a copy folds into the one
listed function that is the same code.
The kept function can be a stub, as when the link kept the copy of a library that is not decompiled. Our stub's code
says nothing then, so the copy must be the same code as the game's own function.

/OPT:ICF folds identical read-only data too. The compiler gives a constant such as static const T a = { 0, 0, 0 } a
COMDAT of its own, so two constants with the same bytes share one address in the game, also when their types differ.
A row of data/folds.csv lists such a copy as it does a function: `kept` is then the game address of the constant that
the game's link kept. The copy folds only when both are read-only and hold the same bytes.

install() makes each Compare made after it run alias_folds() on our image at
the end of reccmp's analysis, with the rows of data/folds.csv.

Needs reccmp, so it runs in .venv.
"""

import csv
import sys
from collections.abc import Callable
from pathlib import Path

from reccmp.compare import core
from reccmp.compare.asm.parse import ParseAsm
from reccmp.types import EntityType, ImageId

import ehdata

TEMPLATE_INSTANCE = "?$"  # in the decorated name of each instance of a template
LISTED_FOLDS = Path("data") / "folds.csv"  # under the tree's root


def listed_folds(root: Path) -> dict[str, list[int]]:
    """{copy_key() of our copy: game addresses of the kept functions or constants} from the rows of ROOT's
    data/folds.csv. A tree without the file has none. A row with no evidence or a row that is there twice stops the
    run."""
    path = root / LISTED_FOLDS
    if not path.exists():
        return {}
    with path.open(encoding="utf-8", newline="") as file:
        rows = list(csv.DictReader(file))
    listed = {}
    for row in rows:
        if not row["evidence"].strip():
            raise SystemExit(f"{LISTED_FOLDS.as_posix()}: the row of {row['copy']} needs its evidence")
        kept = int(row["kept"], 16)
        if kept in listed.setdefault(row["copy"], []):
            raise SystemExit(f"{LISTED_FOLDS.as_posix()}: {row['copy']} has two rows for {row['kept']}")
        listed[row["copy"]].append(kept)
    return listed


def copy_key(entity) -> str | None:
    """How data/folds.csv names the function or constant ENTITY: its decorated name, or its name when it has none, as
    a static one has none."""
    symbol = entity.get("symbol")
    return entity.name if symbol is None else symbol


def alias_folds(db, image, listed: dict[str, list[int]] | None = None, original=None) -> dict[int, int]:
    """Name each fold copy in our IMAGE after the copy the game kept. LISTED: listed_folds(). ORIGINAL: the game's
    image, for a listed copy whose kept function is a stub. Returns {copy: kept copy}, our addresses."""
    listed = listed or {}
    functions = [entity for entity in db.all(ImageId.RECOMP)
                 if entity.entity_type == EntityType.FUNCTION and entity.name and entity.size(ImageId.RECOMP)]
    matched, matched_templates, matched_at = {}, {}, {}
    for entity in functions:
        if entity.matched:
            matched.setdefault(entity.name, []).append(entity)
            matched_templates.setdefault(template(entity.name), []).append(entity)
            matched_at[entity.orig_addr] = entity

    def candidates(entity) -> list:
        symbol = entity.get("symbol")
        key = copy_key(entity)
        if key in listed:
            named = [matched_at[address] for address in listed[key] if address in matched_at]
        elif symbol is None:
            named = matched.get(entity.name, [])
        elif TEMPLATE_INSTANCE in symbol:
            named = matched_templates.get(template(entity.name), [])
        else:
            named = []
        return [kept for kept in named
                if from_game(kept) or kept.size(ImageId.RECOMP) == entity.size(ImageId.RECOMP)]

    def from_game(kept) -> bool:
        return original is not None and bool(kept.get("stub"))

    def kept_code(kept, size: int) -> list[str]:
        if from_game(kept):
            return code(original, kept.orig_addr, size, lambda value: our_address(db, value))
        return our_code(image, kept, folds)

    copies = [(entity, candidates(entity)) for entity in functions if not entity.matched]
    folds, kept_copies = {}, {}
    changed = True
    while changed:
        changed = False
        for copy, candidates in copies:
            if copy.recomp_addr in folds or not candidates:
                continue
            mine = our_code(image, copy, folds)
            same = [kept for kept in candidates if kept_code(kept, copy.size(ImageId.RECOMP)) == mine]
            if len(same) == 1:
                folds[copy.recomp_addr] = same[0].recomp_addr
                kept_copies[copy.recomp_addr] = same[0]
                changed = True
    with db.batch() as batch:
        for address, kept in kept_copies.items():
            batch.set(ImageId.RECOMP, address, computed_name=kept.best_name())
    return folds


def alias_constants(db, image, listed: dict[str, list[int]]) -> dict[int, int]:
    """Name each LISTED constant in our IMAGE that the game has no copy of after the constant the game kept. LISTED:
    listed_folds(). Returns {copy: kept constant}, our addresses."""
    read_only = [region.range for region in image.get_const_regions()]
    constants = [entity for entity in db.all(ImageId.RECOMP)
                 if entity.entity_type == EntityType.DATA and entity.name and entity.size(ImageId.RECOMP)
                 and any(entity.recomp_addr in region for region in read_only)]
    matched_at = {entity.orig_addr: entity for entity in constants if entity.matched}

    def content(entity) -> bytes:
        return image.read(entity.recomp_addr, entity.size(ImageId.RECOMP))

    kept_copies = {}
    for copy in constants:
        if copy.matched:
            continue
        same = [matched_at[address] for address in listed.get(copy_key(copy), [])
                if address in matched_at and content(copy) == content(matched_at[address])]
        if len(same) == 1:
            kept_copies[copy.recomp_addr] = same[0]
    with db.batch() as batch:
        for address, kept in kept_copies.items():
            batch.set(ImageId.RECOMP, address, computed_name=kept.best_name())
    return {address: kept.recomp_addr for address, kept in kept_copies.items()}


def not_folded(db, listed: dict[str, list[int]], folds: dict[int, int]) -> list[str]:
    """The copies of LISTED, by copy_key(), that a function or constant in our image is and that FOLDS (alias_folds and
    alias_constants) lacks: rows that name the wrong one or a copy with other code or bytes. A row whose copy our image
    does not hold is left out."""
    return [copy_key(entity) for entity in db.all(ImageId.RECOMP)
            if entity.entity_type in (EntityType.FUNCTION, EntityType.DATA) and copy_key(entity) in listed
            and not entity.matched and entity.recomp_addr not in folds]


def template(name: str) -> str:
    """NAME without its template arguments: std::list<A,std::allocator<A> >::clear gives std::list::clear."""
    kept, depth = [], 0
    for char in name:
        if char == "<":
            depth += 1
        elif char == ">":
            depth -= 1
        elif depth == 0:
            kept.append(char)
    return "".join(kept)


def our_code(image, function, folds: dict[int, int]) -> list[str]:
    """code() of FUNCTION in our IMAGE, with a fold copy as the copy it folds into."""
    return code(image, function.recomp_addr, function.size(ImageId.RECOMP), lambda value: folds.get(value, value))


def our_address(db, value: int) -> int | None:
    """Our address of what the game has at VALUE, or None."""
    entity = db.get(ImageId.ORIG, value)
    return None if entity is None else entity.recomp_addr


def code(image, start: int, size: int, target: Callable[[int], int | None]) -> list[str]:
    """The instructions of the function at START as reccmp shows them, with each address written the same way in every
    copy: an address inside the function as its offset from the start, its exception handler as what the handler does,
    any other as TARGET gives it."""

    def address(value: int, exact: bool = False, indirect: bool = False) -> str:
        if start <= value < start + size:
            return f"<start+{value - start:#x}>"
        ours = target(value)
        return f"<game {value:#x}>" if ours is None else hex(ours)

    def operand(value: int, exact: bool = False, indirect: bool = False) -> str:
        return ehdata.record(image, value, address) or address(value)

    parser = ParseAsm(addr_test=lambda value, kind: True, name_lookup=operand)
    _, lines = parser.parse_asm(image.read(start, size), start)
    return lines


def install() -> None:
    """Run alias_folds() and alias_constants() on our image after reccmp's last step of analysis, in each Compare made
    from now on. Installing it again changes nothing."""
    last_step = core.complete_partial_strings
    if getattr(last_step, "folds", False):
        return
    images = {}

    def then_alias_folds(db, image_id, binfile, encoding):
        last_step(db, image_id, binfile, encoding)
        images[image_id] = binfile  # the game's comes first
        if image_id == ImageId.RECOMP:
            listed = listed_folds(Path(__file__).resolve().parent.parent)
            folded = alias_folds(db, binfile, listed, images[ImageId.ORIG]) | alias_constants(db, binfile, listed)
            for copy in not_folded(db, listed, folded):
                kept = " or ".join(f"0x{address:08x}" for address in listed[copy])
                print(f"[WARNING] {LISTED_FOLDS.as_posix()}: {copy} does not fold into {kept}: "
                      "no matched function or constant is there, or its code or bytes differ", file=sys.stderr)

    then_alias_folds.folds = True
    core.complete_partial_strings = then_alias_folds
