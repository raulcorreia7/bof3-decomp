from __future__ import annotations

from harness import cparse as decls

ENGINE = "src/engine/slus/f.c"
HEADER = "src/overlays/area/area001/13/area001_13.h"
UNIT = "src/overlays/area/area001/13/g.c"


def rows(files: dict[str, str]) -> list[decls.Problem]:
    """Return the signature rows of a tree of the given files."""
    return decls.signature_rows(decls.Tree(files))


def tree(
    proto: str, definition: str = "MATCH void f(s32 x, u8 y) {\n}\n"
) -> dict[str, str]:
    """Build an engine definition, an image header with ``proto`` and a unit that includes it."""
    return {
        ENGINE: definition,
        HEADER: proto + "\n",
        UNIT: '#include "overlays/area/area001/13/area001_13.h"\nvoid g(void) {\n}\n',
    }


def test_a_prototype_with_other_types_is_a_fault() -> None:
    found = rows(tree("void f(s32 x, s32 y);"))
    assert [(r.name, r.file, r.line) for r in found] == [("f", HEADER, 1)]
    assert "void(s32, s32) vs void(s32, u8)" in found[0].detail


def test_a_sig_kept_comment_keeps_one_prototype() -> None:
    kept = "/* sig-kept: the retail callers pass words. */\nvoid f(s32 x, s32 y);"
    assert rows(tree(kept)) == []
    far = "/* sig-kept: stale. */\n\n\nvoid f(s32 x, s32 y);"
    assert len(rows(tree(far))) == 1


def test_the_definition_of_the_same_image_owns_the_prototype() -> None:
    files = tree("void f(s32 x, s32 y);", "")
    files["src/overlays/area/area001/13/f.c"] = "MATCH void f(s32 x, u8 y) {\n}\n"
    assert [r.name for r in rows(files)] == ["f"]


def test_sdk_long_aliases_preserve_signedness_and_stay_local() -> None:
    header = "include/psyq/libspu.h"
    source = "src/engine/sdk/voice.c"
    definition = "PsyqLong f(PsyqULong mask) { return 0; }\n"
    files = {header: "long f(unsigned long mask);\n", source: definition}
    assert rows(files) == []
    assert len(rows({**files, header: "long f(long mask);\n"})) == 1
    assert len(rows({**files, header: "unsigned long f(unsigned long mask);\n"})) == 1
    assert len(rows(tree(files[header], definition))) == 1
