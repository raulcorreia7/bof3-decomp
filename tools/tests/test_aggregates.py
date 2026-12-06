"""The record evidence aggregates.py reads from GCC 2.7.2 instruction shapes."""

from aggregates import (
    Loc,
    fit,
    global_evidence,
    merge_globals,
    parse_layouts,
    scan,
)

V0, V1, A0, A1, AT, SP, RA = 2, 3, 4, 5, 1, 29, 31


def i_type(op, rs, rt, imm):
    return (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)


def r_type(funct, rs=0, rt=0, rd=0, sa=0):
    return (rs << 21) | (rt << 16) | (rd << 11) | (sa << 6) | funct


def lui(rt, value):
    return i_type(0x0F, 0, rt, (value + 0x8000) >> 16)


def lo(value):
    return value & 0xFFFF


def addiu(rt, rs, imm):
    return i_type(0x09, rs, rt, imm)


def lw(rt, imm, rs):
    return i_type(0x23, rs, rt, imm)


def lh(rt, imm, rs):
    return i_type(0x21, rs, rt, imm)


def sw(rt, imm, rs):
    return i_type(0x2B, rs, rt, imm)


def sh(rt, imm, rs):
    return i_type(0x29, rs, rt, imm)


def sll(rd, rt, sa):
    return r_type(0x00, rt=rt, rd=rd, sa=sa)


def addu(rd, rs, rt):
    return r_type(0x21, rs, rt, rd)


JR_RA = r_type(0x08, RA)
NOP = 0
MEMBER = 0x8014646C
TABLE = 0x80146000


def test_member_read_twice_builds_one_base():
    # g_s.step += 1: GCC builds the member address once and reuses it.
    words = [
        lui(V1, MEMBER),
        addiu(V1, V1, lo(MEMBER)),
        lw(V0, 0, V1),
        NOP,
        addiu(V0, V0, 1),
        JR_RA,
        sw(V0, 0, V1),
    ]
    facts = scan("f", 0x80010000, words)
    vias = {(a.via, a.loc.off) for a in facts.accesses}
    assert vias == {("base", MEMBER)}
    assert global_evidence("img", [facts])[0][0] == "base"


def test_scalar_access_is_one_lui_each():
    words = [lui(V0, MEMBER), lw(V0, lo(MEMBER), V0), JR_RA, NOP]
    facts = scan("f", 0x80010000, words)
    assert [a.via for a in facts.accesses] == ["macro"]
    assert global_evidence("img", [facts]) == []


def test_index_chain_gives_stride_and_members():
    # g_recs[i].b + g_recs[i].e for a 12-byte record: (i * 3) << 2, one index, two addends.
    words = [
        sll(V0, A0, 1),
        addu(V0, V0, A0),
        sll(V0, V0, 2),
        lui(AT, TABLE + 4),
        addu(AT, AT, V0),
        lh(V1, lo(TABLE + 4), AT),
        lui(AT, TABLE + 8),
        addu(AT, AT, V0),
        lw(V0, lo(TABLE + 8), AT),
        JR_RA,
        addu(V0, V0, V1),
    ]
    facts = scan("f", 0x80010000, words)
    assert {(a.loc.off, a.stride, a.width) for a in facts.accesses} == {
        (TABLE + 4, 12, 2),
        (TABLE + 8, 12, 4),
    }
    evidence = global_evidence("img", [facts])
    assert [kind for kind, *_ in evidence] == ["stride"]
    (group,) = merge_globals("img", evidence, {})
    assert group.stride == 12 and set(group.members) == {TABLE + 4, TABLE + 8}


def test_word_copy_into_the_frame():
    words = [
        addiu(SP, SP, -32),
        sw(RA, 24, SP),
        lui(A1, TABLE),
        addiu(A1, A1, lo(TABLE)),
        lw(V0, 0, A1),
        lw(V1, 4, A1),
        sw(V0, 16, SP),
        sw(V1, 20, SP),
        lw(RA, 24, SP),
        addiu(SP, SP, 32),
        JR_RA,
        NOP,
    ]
    facts = scan("f", 0x80010000, words)
    assert facts.frame == 32 and 24 in facts.saved
    assert {(c.src.off, c.dst) for c in facts.copies} == {
        (TABLE, Loc("stack", "", 16)),
        (TABLE + 4, Loc("stack", "", 20)),
    }


def test_address_taken_slot_is_recorded():
    jal = (0x03 << 26) | ((0x80020000 >> 2) & 0x3FFFFFF)
    words = [addiu(SP, SP, -32), sw(RA, 24, SP), sh(A0, 18, SP), jal, addiu(A0, SP, 16)]
    facts = scan("f", 0x80010000, words)
    assert facts.taken == {16: [0x80010010]}
    assert facts.calls[0].args[0].tok == "sp" and facts.calls[0].args[0].c == 16


LAYOUT_DUMP = """
*** Dumping AST Record Layout
         0 | struct __probe_SVECTOR
         0 |   SVECTOR x
         0 |     short vx
         2 |     short vy
         4 |     short vz
         6 |     short pad
           | [sizeof=8, align=2]

*** Dumping AST Record Layout
         0 | struct __probe_Pair
         0 |   Pair x
         0 |     s32 a
         4 |     u8[4] b
           | [sizeof=8, align=4]
"""


def test_layouts_and_fit():
    layouts = parse_layouts(LAYOUT_DUMP)
    assert [(leaf.off, leaf.width) for leaf in layouts["Pair"].leaves] == [
        (0, 4),
        (4, 1),
        (5, 1),
        (6, 1),
        (7, 1),
    ]
    halves = {0: {(2, True)}, 2: {(2, True)}, 4: {(2, True)}}
    assert fit(layouts, halves, 6) == ["SVECTOR"]
    assert fit(layouts, {0: {(4, None)}, 5: {(1, False)}}, 6) == ["Pair"]
