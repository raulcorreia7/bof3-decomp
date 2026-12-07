"""bodyfit rewrites a function body through a statement tree and keeps what the compiler proves equal."""

from __future__ import annotations

import subprocess
from pathlib import Path

import bodyfit as bf

SKIP = """\
/* Tests a flag. */
MATCH s32 Skip(s32 a) {
    s32 result;

    result = 0;
    if (a == 1) {
        /* one is handled elsewhere */
        goto done;
    }
    result = 5;
done:
    return result;
}"""

TWO = """\
MATCH s32 Pick(s32 a) {
    s32 result;

    if (a < 3) {
        goto one;
    }
    result = 0;
    return result;
one:
    result = 1;
    return result;
}"""

LOOP = """\
MATCH void Spin(s32 n) {
    s32 i;

    i = 0;
loop:
    Work(i);
    i++;
    /* A structured loop would hoist the table bases. */
    if (i < n) {
        goto loop;
    }
}"""


def parse(text: str):
    return bf.parse_function(text)


def rules(*names: str):
    return [r for r in bf.RULES if r[0] in names]


def first(name: str, text: str):
    cur = parse(text)
    return [(site, tree) for site, tree in dict(bf.RULES)[name](cur)], cur


def test_a_function_renders_back_to_the_same_tokens() -> None:
    for text in (SKIP, TWO, LOOP):
        head, body, tail = parse(text)
        assert bf.canon(bf.render_function(head, body, tail)) == bf.canon(text)


def test_negate_flips_a_comparison_and_wraps_a_logical_condition() -> None:
    assert bf.negate("a == 1") == "a != 1"
    assert bf.negate("x < y") == "x >= y"
    assert bf.negate("!f") == "f"
    assert bf.negate("a && b") == "!(a && b)"
    assert bf.negate("flags") == "!flags"


ELSE = """\
MATCH s32 Arm(s32 a) {
    s32 result;

    result = 0;
    if (a == 1) {
        result = 2;
        goto done;
    }
    result = 5;
done:
    return result;
}"""


def test_a_forward_goto_becomes_an_else_arm_and_loses_its_label() -> None:
    cands, cur = first("goto_skip", ELSE)
    assert len(cands) == 1
    new = bf.render_function(*cands[0][1])
    assert "goto" not in new
    assert "done:" not in new
    assert "} else {" in new
    assert bf.ngoto(cur[1]) == 1


def test_a_goto_to_the_else_tail_negates_the_condition_when_the_arm_is_only_the_jump() -> (
    None
):
    cands, _ = first("goto_skip", TWO)
    new = bf.render_function(*cands[0][1])
    assert "goto" not in new
    assert "if (a >= 3)" in new


def test_a_backward_goto_becomes_a_do_while_and_the_disproved_note_is_deleted() -> None:
    cands, cur = first("goto_loop", LOOP)
    assert cands
    _, tree = cands[0]
    deleted = bf.reattach(cur[1], tree[1])
    new = bf.render_function(*tree)
    assert "do {" in new
    assert "} while (i < n);" in new
    assert deleted == ["/* A structured loop would hoist the table bases. */"]


def test_a_comment_of_a_removed_statement_moves_to_the_next_survivor() -> None:
    cands, cur = first("goto_skip", SKIP)
    tree = cands[0][1]
    assert bf.reattach(cur[1], tree[1]) == []
    assert "one is handled elsewhere" in bf.render_function(*tree)


def test_a_rewrite_that_keeps_every_goto_does_not_read_better() -> None:
    _, body, _ = parse(SKIP)
    assert not bf.reads_better("goto_skip", body, body)
    assert bf.reads_better("cast_drop", body, body)
    assert not bf.reads_better("reg_plain", body, body)


def test_a_dead_temporary_before_a_return_collapses() -> None:
    cands, _ = first(
        "retcollapse", "MATCH s32 F(void) {\n    s32 r;\n    r = G();\n    return r;\n}"
    )
    new = bf.render_function(*cands[0][1])
    assert "return G();" in new
    assert "s32 r;" not in new


def test_a_pointer_cast_is_dropped_with_its_operand_parentheses() -> None:
    cands, _ = first(
        "cast_drop",
        "MATCH void F(void) {\n    Use(*(u8*)(p));\n    Use(((u8*)q)[1]);\n}",
    )
    out = [bf.render_function(*t) for _, t in cands]
    assert any("Use(*p);" in o for o in out)
    assert any("Use(q[1]);" in o for o in out)


def test_the_compiler_log_is_kept_and_a_new_warning_rejects_the_candidate(
    tmp_path: Path, monkeypatch
) -> None:
    monkeypatch.setattr(bf, "WORK", str(tmp_path))
    meas = bf.Measure({"src/a.c": "emi/a"})
    meas.base_warn["src/a.c"] = False

    def fake(cmd, env, **_kw):
        Path(env["MATCH_LOG"]).write_text(
            "a.c:3: warning: assignment from incompatible pointer type\n"
        )
        return subprocess.CompletedProcess(cmd, 0, "", "")

    monkeypatch.setattr(subprocess, "run", fake)
    assert meas.run("src/a.c", "F", None, "x")[0] == "WARN"
    meas.base_warn["src/a.c"] = True
    assert meas.run("src/a.c", "F", None, "x")[0] == "MATCH"


HELPERS = """\
MATCH s32 Pinned(s32 a) {
    FAKE_REG(s32, x, "s0");
    s32 y;

    x = a + 1;
    y = x * 2;
    FAKE_BARRIER();
    return y;
}"""


def test_every_helper_is_dropped_together_then_forms_stand_in() -> None:
    cands, cur = first("helper_combo", HELPERS)
    sites = [s for s, _ in cands]
    assert sites[0] == "none plain"
    assert "none register" in sites
    assert "swap decls 0" in sites
    assert any(s.startswith("type x") for s in sites)
    plain = bf.render_function(*cands[0][1])
    assert "FAKE_" not in plain
    assert "s32 x;" in plain
    assert bf.nhelpers(cur[1]) == 2
    assert all(bf.nhelpers(t[1]) < 2 for _, t in cands)


TAIL = """\
MATCH s8 Hook(s32 a) {
    s32 shifted;

    switch (a) {
        case 1:
            shifted = F(a) << 0x18;
            goto out;
        case 2:
            shifted = G(a) << 0x18;
            goto out;
        out:
            return shifted >> 0x18;
        default:
            return 0;
    }
}"""


def test_gotos_to_a_return_tail_fold_into_returns_and_the_shift_pair_becomes_a_cast() -> (
    None
):
    cands, cur = first("goto_tail", TAIL)
    sites = [s for s, _ in cands]
    assert "out copy x2" in sites
    assert "out fold x2" in sites
    tree = dict(cands)["out fold x2"]
    text = bf.render_function(*tree)
    assert "goto" not in text
    assert "return (F(a) << 0x18) >> 0x18;" in text
    assert text.count("shifted") == 1
    casts, _ = first("shift_cast", text)
    assert "return (s8)F(a);" in bf.render_function(*casts[0][1])


def test_an_unread_local_and_a_return_cast_go() -> None:
    src = "MATCH s8 F(void) {\n    s32 unused;\n    s32 used;\n\n    used = G();\n    Use(used);\n    return (s8)H();\n}"
    cands, _ = first("dead_local", src)
    assert [s.split()[0] for s, _ in cands] == ["unused"]
    assert "unused" not in bf.render_function(*cands[0][1])
    cands, _ = first("ret_cast", src)
    assert "return H();" in bf.render_function(*cands[0][1])


def test_a_byte_cast_through_a_record_pointer_becomes_its_member(monkeypatch) -> None:
    monkeypatch.setattr(
        bf, "members_at", lambda rtype, off: [("steps", "u8")] if off == 7 else []
    )
    monkeypatch.setattr(bf, "global_types", lambda: {"g_State": ("ScriptState", True)})
    cands, _ = first(
        "cast_member", "MATCH void F(s32 v) {\n    ((u8*)g_State)[7] = v;\n}"
    )
    assert "g_State->steps = v;" in bf.render_function(*cands[0][1])


def test_the_first_difference_is_one_short_line() -> None:
    out = (
        "differs: x, first difference at 0x801AC904 (+0x14, instruction 6 of 56)\n"
        "  retail    801AC904:  0806b272   j 0x801ac9c8\n"
        "  candidate 801AC904:  1440000a   bnez v0,0x801ac930"
    )
    assert (
        bf.first_difference(out)
        == "+0x14 #6/56 retail 0806b272 j 0x801ac9c8 | cand 1440000a bnez v0,0x801ac930"
    )


def test_a_field_access_through_a_record_pointer_becomes_its_member(
    monkeypatch,
) -> None:
    monkeypatch.setattr(
        bf, "members_at", lambda rtype, off: [("timer", "u8")] if off == 0x75 else []
    )
    monkeypatch.setattr(bf, "global_types", lambda: {})
    src = "MATCH void F(Actor* rec) {\n    rec->x = FIELD(u8, rec, 0x75u);\n}"
    cands, _ = first("field_member", src)
    assert "rec->x = rec->timer;" in bf.render_function(*cands[0][1])


def test_a_literal_address_becomes_the_declared_global(monkeypatch) -> None:
    monkeypatch.setattr(
        bf, "declared_at", lambda addr: ("u8", False) if addr == 0x80145E98 else None
    )
    cands, _ = first(
        "mem_global", "MATCH void F(void) {\n    G(MEM(u8, 0x80145E98u));\n}"
    )
    assert "G(D_80145E98);" in bf.render_function(*cands[0][1])
