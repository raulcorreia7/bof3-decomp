"""Verify rock cell-blocked UB fix, K&R prototype fixes, and live leader checks."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT

PROBE = r"""
#include <assert.h>
#include <stdint.h>
#include <string.h>

typedef int32_t  s32;
typedef uint32_t u32;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int8_t   s8;
typedef uint8_t  u8;

#define MATCH
#define HALF_MASK         0xFFFF
#define BYTE_MASK         0xFF
#define CHAR_ID_PECO      4
#define CHAR_ID_TEEPO     5
#define CHAR_ID_REI       2
#define PARTY_ORDER_FIELD 0
#define ACTOR_INTERACTION_PENDING 0x04

typedef union {
    s32 fixed;
    struct { u16 frac; s16 whole; } part;
} Coord;
#define COORD_FRAC(c) ((c).part.frac)
#define COORD_INT(c)  ((c).part.whole)

typedef struct { s32 width; s32 height; } MapBundle;
typedef struct {
    struct { s32 character_id; } chr;
} Member;
typedef struct {
    Member members[3];
} GameState;
typedef struct {
    struct { u8 order[2][3]; } party;
} SaveData;
typedef struct {
    struct { Coord z; } pos;
} RockActor;
typedef struct {
    u8 interaction_flags;
    u8 vars[4];
} TriggerActor;

static u16       s_grid[4 * 4];
static MapBundle s_bundle = {4, 4};
static GameState g_Game;
static SaveData  g_SaveData;
static RockActor s_rock;
static s32       s_last_hx;
static s32       s_last_hy;
static s16       s_sample_height;
static s32       s_cell_code;

#define AREA_MAP_GRID    s_grid
#define AREA_MAP_BUNDLE  (&s_bundle)
#define AREA_MAP_GRID_ROW(y) (&s_grid[(y) * 4])
#define SELF(t)          (&s_rock)

static inline u16 Seam_MapGridCell(const u16* grid, s32 x, s32 y, s32 w, s32 h) {
    if (x < 0 || y < 0 || x >= w || y >= h) {
        return 0;
    }
    return grid[x + y * w];
}

static s16 Area_HeightSample(s32 x, s32 y) {
    s_last_hx = x;
    s_last_hy = y;
    return s_sample_height;
}

static s32 Area_CellGetCode(s32 x, s32 y) {
    (void)x; (void)y;
    return s_cell_code;
}

#include "hooks/mods.h"

static s32 Actor_RockIsCellBlocked(s32 raw_x, s32 raw_y HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS) {
    s16   x = (s16)raw_x;
    s16   y = (s16)raw_y;
    Coord org;
    s16   ix = x;
    s16   iy = y;
    s16   dist;
    s32   tile;
    s16   counter;

    if (HOOK_ROCK_CELL_EMPTY(ix, iy)) {
        return 1;
    }
    COORD_FRAC(org) = 0;
    COORD_INT(org)  = x;
    dist            = Area_HeightSample(org.fixed, HOOK_ROCK_CELL_BLOCKED_Y(y, stale_a3));
    tile            = Area_CellGetCode(ix, iy);
    counter         = COORD_INT(SELF(Actor)->pos.z);
    if (counter - dist < 257 && (tile & 0xF0) == 0xF0) {
        return 1;
    }
    if (counter == dist) {
        if ((tile & BYTE_MASK) == 0x10 || (tile & 0xF0) == 0x20 || (tile & 0xF0) == 0xA0) {
            return 1;
        }
        return 0;
    }
    return counter < dist ? 1 : 0;
}

int main(void) {
    s_grid[2 + 3 * 4] = 1;
    s_sample_height   = 10;
    s_cell_code       = 0;
    s_rock.pos.z.part.whole = 10;

    /* 1. Valid 2-arg call: exact packed y coordinate, zero uninitialized read. */
    assert(Actor_RockIsCellBlocked(2, 3) == 0);
    assert(s_last_hx == (2 << 16));
    assert(s_last_hy == (3 << 16));

    /* 2. Out-of-bounds cells are safely blocked via Seam_MapGridCell. */
    assert(Actor_RockIsCellBlocked(-1, 3) == 1);
    assert(Actor_RockIsCellBlocked(4, 3) == 1);
    assert(Actor_RockIsCellBlocked(2, -1) == 1);
    assert(Actor_RockIsCellBlocked(2, 4) == 1);

    /* 3. Live field leader wins over stale party.order[FIELD][0]. */
    g_SaveData.party.order[PARTY_ORDER_FIELD][0] = 0;
    g_Game.members[0].chr.character_id           = CHAR_ID_PECO;
    assert(HOOK_SELECT(*g_SaveData.party.order[PARTY_ORDER_FIELD], g_Game.members[0].chr.character_id) == CHAR_ID_PECO);

    g_Game.members[0].chr.character_id = CHAR_ID_REI;
    assert(HOOK_SELECT(g_SaveData.party.order[PARTY_ORDER_FIELD][0], g_Game.members[0].chr.character_id) == CHAR_ID_REI);

    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires GCC")
def test_rock_and_shrine_matching_identity() -> None:
    snippet = """
#define HALF_MASK 0xFFFF
#define AREA_MAP_GRID_ROW(y) grid[(y)]
#define HOOK_ROCK_CELL_DEF 1
#include "platform/config.h"
#include "match/match.h"
#include "hooks/mods.h"
s32 Actor_RockIsCellBlocked FAKE_OMIT_PROTO((s32 raw_x, s32 raw_y));
void UI_WindowDrawPanelBox FAKE_OMIT_PROTO((s16 x, s16 y, u8 w, u8 h));
s32 def(s32 raw_x, s32 raw_y HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS) {
    if (HOOK_ROCK_CELL_EMPTY(raw_x, raw_y)) { return 1; }
    return HOOK_ROCK_CELL_BLOCKED_Y(raw_y, stale_a3) + HOOK_SELECT(stale_a2, raw_x);
}
"""
    proc = subprocess.run(
        [
            "gcc",
            "-E",
            "-P",
            "-Iinclude",
            "-DTARGET_PSX=1",
            "-DMATCHING=1",
            "-DPSX_ABI=1",
            '-DASM_DIR="build/asm/test"',
            "-x",
            "c",
            "-",
        ],
        cwd=ROOT,
        input=snippet,
        capture_output=True,
        text=True,
        check=True,
    )
    tail = "\n".join(line.strip() for line in proc.stdout.splitlines() if line.strip())
    assert "s32 Actor_RockIsCellBlocked ();" in tail
    assert "void UI_WindowDrawPanelBox ();" in tail
    assert "s32 def(s32 raw_x, s32 raw_y , s32 stale_a2, s32 stale_a3)" in tail
    assert "grid[(raw_y)][raw_x] == 0" in tail
    assert "Seam_MapGridCell" not in tail


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC",
)
@pytest.mark.parametrize(
    "extra_flags",
    [[], ["-fsanitize=undefined", "-fno-sanitize-recover=undefined"]],
)
def test_rock_and_shrine_host_ub_free(tmp_path: Path, extra_flags: list[str]) -> None:
    harness = tmp_path / "harness.c"
    harness.write_text(PROBE)
    binary = tmp_path / "rock_shrine_test"
    cmd = [
        "gcc",
        "-std=gnu90",
        "-O2",
        "-Wall",
        "-Wextra",
        "-Werror",
        "-DTARGET_PSX=0",
        "-fwrapv",
        *extra_flags,
        "-Iinclude",
        str(harness),
        "-o",
        str(binary),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([binary], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
