"""Verify widescreen screen-effect, culling, panel, and audio macros."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT

VIEWPORT_HOOK = r"""
#define DECOMP_FEATURE_WIDESCREEN 1
extern int s_ws_left;
extern int s_ws_right;
#define HOOK_VIEWPORT_LEFT()  (s_ws_left)
#define HOOK_VIEWPORT_RIGHT() (s_ws_right)
extern int s_cue_culling;
#define VIEWPORT_WORLDMAP_CLOUD_DEPTH(otz, cue) (s_cue_culling ? (cue) : (otz))
"""

HARNESS = r"""
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#define SCREEN_WIDTH           320
#define SCREEN_HEIGHT          240
#define SCREEN_HALF_WIDTH      160
#define SCREEN_HALF_HEIGHT     120
#define AREA_CELL_GRID_ROWS    56
#define ANGLE_45               512
#define ACTOR_FLAG_OFFSCREEN   0x80
#define MENU_PANEL_HIDDEN_X    (-150)
#define SE_TRANSITION_X_MARGIN 40
#define SE_PAN_DISTANCE        480
#define PERCENT_FULL           100
#define GFX_LAYER_UI           0
#define GFX_LAYER_EFFECT_FRONT 1

typedef struct {
    int16_t x0, y0;
    int16_t w, h;
    uint8_t r0, g0, b0;
    int     semi;
} TILE;

typedef struct {
    int16_t vx;
    int16_t vz;
} TestAngle;

typedef struct {
    int16_t sort_key;
    struct {
        uint8_t flags;
    } header;
} TestActor;

typedef struct {
    uint8_t state;
    struct {
        int16_t vx;
    } pos;
} TestPanel;

#define SetTile(p)                  memset((p), 0, sizeof(*(p)))
#define SetSemiTrans(p, v)          ((p)->semi = (v))
#define PSX_SET_SEMI_TRANSPARENT(p) ((p)->semi = 1)
#define setXY0(p, x, y)             ((p)->x0 = (int16_t)(x), (p)->y0 = (int16_t)(y))
#define setWH(p, ww, hh)            ((p)->w = (int16_t)(ww), (p)->h = (int16_t)(hh))
#define setRGB0(p, r, g, b)         ((p)->r0 = (uint8_t)(r), (p)->g0 = (uint8_t)(g), (p)->b0 = (uint8_t)(b))

static TILE      s_tiles[8];
static int       s_tile_count;
static int       s_tile_layers[8];
static TestAngle g_AreaCameraAngle;
static TestPanel g_UIPanelTasks[2];
static TestPanel* g_UIPanelCurrent;
static int16_t   s_seen_panel_x;
int              s_ws_left;
int              s_ws_right;
int              s_cue_culling;

#define GFX_CURSOR(type)       (&s_tiles[s_tile_count])
#define GFX_AddPrim(layer, sz) ((void)(sz), s_tile_layers[s_tile_count++] = (layer))

static void RecordPanelX(void) {
    s_seen_panel_x = g_UIPanelCurrent->pos.vx;
}

static void MovePanelX(void) {
    s_seen_panel_x            = g_UIPanelCurrent->pos.vx;
    g_UIPanelCurrent->pos.vx  = 120;
}

#include "hooks/viewport.h"

static void SetViewport(int left, int right) {
    s_ws_left             = left;
    s_ws_right            = right;
    s_tile_count          = 0;
    g_AreaCameraAngle.vx  = -682;
    g_AreaCameraAngle.vz  = ANGLE_45;
    memset(s_tiles, 0, sizeof(s_tiles));
    memset(s_tile_layers, 0, sizeof(s_tile_layers));
}

static int InsideHexadecagonEllipse(double x, double y, double rx, double ry) {
    double dx    = (x - (double)SCREEN_HALF_WIDTH) / rx;
    double dy    = (y - (double)SCREEN_HALF_HEIGHT) / ry;
    double chord = cos(3.14159265358979323846 / 16.0);
    return (dx * dx + dy * dy) <= (chord * chord);
}

static void TestGridActorSort(int16_t sort_key, uint16_t* out_sort, uint8_t* out_flags, int* out_kept) {
    TestActor task;
    uint16_t  sort = 0xFFFF;
    task.sort_key     = sort_key;
    task.header.flags = 0;
    *out_kept         = 0;
    *out_sort         = sort;
    *out_flags        = 0;
    VIEWPORT_GRID_ACTOR_SORT_OR_CULL(&task, sort);
    *out_sort  = sort;
    *out_flags = task.header.flags;
    *out_kept  = 1;
}

int main(void) {
    const int cases[][2] = {
        {0, 320},
        {-53, 373},
        {-126, 446},
        {-213, 533},
    };
    size_t i;

    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        int       left   = cases[i][0];
        int       right  = cases[i][1];
        int       margin = -left > (right - SCREEN_WIDTH) ? -left : (right - SCREEN_WIDTH);
        int       rx;
        int       init_x;
        int       iris_r;
        int32_t   row;
        TestActor actor;
        uint16_t  sort;
        uint8_t   flags;
        int       kept;
        int       teepo_x;
        int       teepo_step;
        int       teepo_end;
        int       teepo_frames;
        int       pan;

        SetViewport(left, right);

        /* 1. Mine vignette covers all 4 corners strictly inside the 16-gon ring. */
        rx     = VIEWPORT_VIGNETTE_OUTER_RX();
        init_x = VIEWPORT_VIGNETTE_INIT_OUTER_X();
        assert(init_x == SCREEN_HALF_WIDTH + rx);
        assert(InsideHexadecagonEllipse((double)left, 0.0, (double)rx, 180.0));
        assert(InsideHexadecagonEllipse((double)right, 0.0, (double)rx, 180.0));
        assert(InsideHexadecagonEllipse((double)left, (double)SCREEN_HEIGHT, (double)rx, 180.0));
        assert(InsideHexadecagonEllipse((double)right, (double)SCREEN_HEIGHT, (double)rx, 180.0));
        VIEWPORT_VIGNETTE_FILL_MARGINS(GFX_LAYER_UI);
        assert(s_tile_count == 0);

        /* 2. Contest ring max radius expands by 2 * margin. */
        assert(VIEWPORT_RING_MAX_RADIUS(384) == 384 + margin * 2);

        /* 3. Screen-space glows scale with the viewport. */
        assert(VIEWPORT_ARENA_RADIUS(0) == 0);
        assert(VIEWPORT_ARENA_RADIUS(0x160) >= (0x160 * (right - left)) / SCREEN_WIDTH);
        assert(VIEWPORT_ARENA_RADIUS(0x120) >= (0x120 * (right - left)) / SCREEN_WIDTH);

        /* 4. Ending iris outer skirt scales and stays inside s16 after >> 6. */
        iris_r = VIEWPORT_IRIS_OUTER_RADIUS(25);
        assert(iris_r >= (25 * (right - left)) / SCREEN_WIDTH);
        assert((4096 * iris_r) >> 6 <= 32767);

        /* 5. Ending snapshot fills side margins only when opaque and widescreen. */
        s_tile_count = 0;
        VIEWPORT_ENDING_SNAPSHOT_MARGINS(1, 0x80);
        assert(s_tile_count == 0);
        VIEWPORT_ENDING_SNAPSHOT_MARGINS(0, 0x80);
        if (margin == 0) {
            assert(s_tile_count == 0);
        } else {
            assert(s_tile_count == 2);
            assert(s_tile_layers[0] == GFX_LAYER_EFFECT_FRONT);
            assert(s_tiles[0].semi == 0 && s_tiles[0].x0 == left && s_tiles[0].w == -left);
            assert(s_tiles[1].semi == 0 && s_tiles[1].x0 == SCREEN_WIDTH && s_tiles[1].w == right - SCREEN_WIDTH);
        }

        /* 6. Extended-ring cell rows clamp into [0..AREA_CELL_GRID_ROWS - 2] (0..54) in widescreen or rotated camera. */
        row = -5;
        if (margin == 0) {
            assert(!VIEWPORT_CELL_ROW_IN_RANGE(row));
            g_AreaCameraAngle.vz = ANGLE_45 + 64;
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == 0);
            row = AREA_CELL_GRID_ROWS - 1;
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == AREA_CELL_GRID_ROWS - 2);
            g_AreaCameraAngle.vz = ANGLE_45;
        } else {
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == 0);
            row = AREA_CELL_GRID_ROWS - 1;
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == AREA_CELL_GRID_ROWS - 2);
            row = 60;
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == AREA_CELL_GRID_ROWS - 2);
            row = -48;
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == 0);
            row = -49;
            assert(!VIEWPORT_CELL_ROW_IN_RANGE(row));
            row = AREA_CELL_GRID_ROWS + 47;
            assert(VIEWPORT_CELL_ROW_IN_RANGE(row) && row == AREA_CELL_GRID_ROWS - 2);
            row = AREA_CELL_GRID_ROWS + 48;
            assert(!VIEWPORT_CELL_ROW_IN_RANGE(row));
        }

        /* 7. Extended-ring actor sort row key clamps [-48..0x36+48] into [0..0x36]. */
        actor.sort_key = -48;
        assert(VIEWPORT_ACTOR_SORT_ROW_KEY(&actor, 0) == 0);
        actor.sort_key = 0x36 + 48;
        assert(VIEWPORT_ACTOR_SORT_ROW_KEY(&actor, 0) == (0x36 << 8));
        actor.sort_key = 10;
        assert(VIEWPORT_ACTOR_SORT_ROW_KEY(&actor, -2) == (8 << 8));

        /* 8. Grid actor sort/cull keeps offscreen flag tied strictly to retail bounds. */
        TestGridActorSort(-48, &sort, &flags, &kept);
        assert(kept == 1 && (flags & ACTOR_FLAG_OFFSCREEN) != 0 && sort == 0);
        TestGridActorSort(0x37 + 47, &sort, &flags, &kept);
        assert(kept == 1 && (flags & ACTOR_FLAG_OFFSCREEN) != 0 && sort == (0x36 << 8));
        TestGridActorSort(20, &sort, &flags, &kept);
        assert(kept == 1 && flags == 0 && sort == (20 << 8));
        TestGridActorSort(-49, &sort, &flags, &kept);
        assert(kept == 0);
        TestGridActorSort(0x37 + 48, &sort, &flags, &kept);
        assert(kept == 0);

        /* 9. World-map cloud draw range expands monotonically. */
        assert(VIEWPORT_WORLDMAP_CLOUD_RANGE(26) == 26 + (margin + 15) / 16);

        /* 10. Parked UI panel dispatch shifts margins, skips message box panel 0, and preserves callback writes. */
        g_UIPanelCurrent          = &g_UIPanelTasks[1];
        g_UIPanelTasks[1].state   = 0;
        g_UIPanelTasks[1].pos.vx  = SCREEN_WIDTH;
        VIEWPORT_DISPATCH_UI_PANEL(RecordPanelX);
        assert(s_seen_panel_x == right && g_UIPanelTasks[1].pos.vx == SCREEN_WIDTH);
        g_UIPanelTasks[1].pos.vx = -170;
        VIEWPORT_DISPATCH_UI_PANEL(RecordPanelX);
        assert(s_seen_panel_x == (margin == 0 ? -170 : -170 + left - 64) && g_UIPanelTasks[1].pos.vx == -170);
        g_UIPanelTasks[1].pos.vx = 80;
        VIEWPORT_DISPATCH_UI_PANEL(RecordPanelX);
        assert(s_seen_panel_x == 80 && g_UIPanelTasks[1].pos.vx == 80);
        g_UIPanelTasks[1].pos.vx = SCREEN_WIDTH;
        VIEWPORT_DISPATCH_UI_PANEL(MovePanelX);
        assert(s_seen_panel_x == right && g_UIPanelTasks[1].pos.vx == 120);
        g_UIPanelCurrent          = &g_UIPanelTasks[0];
        g_UIPanelTasks[0].state   = 0;
        g_UIPanelTasks[0].pos.vx  = SCREEN_WIDTH;
        VIEWPORT_DISPATCH_UI_PANEL(RecordPanelX);
        assert(s_seen_panel_x == SCREEN_WIDTH && g_UIPanelTasks[0].pos.vx == SCREEN_WIDTH);

        /* 11. Panel offscreen anchors & step. */
        assert(VIEWPORT_PANEL_OFF_RIGHT() == right);
        assert(VIEWPORT_PANEL_OFF_LEFT(-170) == (left < 0 ? left - 170 - 32 : -170));
        assert(VIEWPORT_PANEL_STEP_X(32) == 32 + (margin + 4) / 5);

        /* 12. Teepo shade wipe covers full viewport in ~39-42 frames. */
        teepo_x      = VIEWPORT_TEEPO_SHADE_START();
        teepo_step   = VIEWPORT_TEEPO_SHADE_STEP(0xA);
        teepo_end    = VIEWPORT_TEEPO_SHADE_END(0x191);
        teepo_frames = 0;
        while (teepo_x < teepo_end) {
            teepo_x += teepo_step;
            teepo_frames++;
        }
        assert(teepo_frames >= 38 && teepo_frames <= 43);

        /* 13. Corner anchors & sky clouds. */
        assert(VIEWPORT_CORNER_LEFT_X(0x30) == left + 0x30);
        assert(VIEWPORT_CORNER_RIGHT_X(0x140) == right);
        assert(VIEWPORT_CLOUD_END(3) >= 3);

        /* 14. Pillar culling widens symmetrically. */
        assert(!VIEWPORT_PILLAR_OFFSCREEN_X(left - 0x14));
        assert(VIEWPORT_PILLAR_OFFSCREEN_X(left - 0x15));
        assert(!VIEWPORT_PILLAR_OFFSCREEN_X(right + 0x14));
        assert(VIEWPORT_PILLAR_OFFSCREEN_X(right + 0x15));

        /* 15. Stereo transition pan & pan distance. */
        VIEWPORT_SE_TRANSITION_PAN(left - SE_TRANSITION_X_MARGIN - 1, pan);
        assert(pan == 0);
        VIEWPORT_SE_TRANSITION_PAN(right + SE_TRANSITION_X_MARGIN + 1, pan);
        assert(pan == PERCENT_FULL);
        VIEWPORT_SE_TRANSITION_PAN(SCREEN_HALF_WIDTH, pan);
        assert(pan == 50);
        assert(VIEWPORT_SE_PAN_DISTANCE(SE_PAN_DISTANCE) >= (SE_PAN_DISTANCE * (right - left)) / SCREEN_WIDTH);
    }

    /* Extreme 32:9+ sky clouds. */
    SetViewport(-300, 620);
    assert(VIEWPORT_CLOUD_START() == -2);
    assert(VIEWPORT_CLOUD_END(3) == 4);

    /* A visible cloud may have zero fog. The host can retain historical cue culling. */
    s_tile_count = 0;
    VIEWPORT_WORLDMAP_CLOUD_SUBMIT(200, 0, 0, GFX_LAYER_UI, sizeof(TILE));
    VIEWPORT_WORLDMAP_CLOUD_SUBMIT(0, 200, 0, GFX_LAYER_UI, sizeof(TILE));
    VIEWPORT_WORLDMAP_CLOUD_SUBMIT(200, 1, 1u << 17, GFX_LAYER_UI, sizeof(TILE));
    assert(s_tile_count == 1);
    s_cue_culling = 1;
    VIEWPORT_WORLDMAP_CLOUD_SUBMIT(200, 0, 0, GFX_LAYER_UI, sizeof(TILE));
    assert(s_tile_count == 1);
    VIEWPORT_WORLDMAP_CLOUD_SUBMIT(200, 1, 0, GFX_LAYER_UI, sizeof(TILE));
    assert(s_tile_count == 2);

    /* Extreme asymmetric mine vignette stays inside widened 16-gon ring. */
    SetViewport(-500, 320);
    assert(InsideHexadecagonEllipse(-500.0, 0.0, (double)VIEWPORT_VIGNETTE_OUTER_RX(), 180.0));
    assert(InsideHexadecagonEllipse(-500.0, (double)SCREEN_HEIGHT, (double)VIEWPORT_VIGNETTE_OUTER_RX(), 180.0));
    VIEWPORT_VIGNETTE_FILL_MARGINS(GFX_LAYER_UI);
    assert(s_tile_count == 0);

    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires GCC")
def test_widescreen_screen_effects_matching_identity() -> None:
    snippet = """
#define AREA_CELL_GRID_ROWS 55
#define ACTOR_FLAG_OFFSCREEN 0x80
#define SE_TRANSITION_X_MARGIN 40
#define PERCENT_FULL 100
typedef struct { int sort_key; struct { unsigned char flags; } header; } TActor;
extern void dummy_fn(void);
#include "hooks/viewport.h"
int a = VIEWPORT_VIGNETTE_INIT_OUTER_X();
int b = VIEWPORT_VIGNETTE_OUTER_RX();
int c = VIEWPORT_RING_MAX_RADIUS(384);
int d = VIEWPORT_ARENA_RADIUS(0x160);
int e = VIEWPORT_IRIS_OUTER_RADIUS(25);
int g = VIEWPORT_WORLDMAP_CLOUD_RANGE(26);
int h = VIEWPORT_PANEL_OFF_RIGHT();
int j = VIEWPORT_PANEL_OFF_LEFT(-170);
int k = VIEWPORT_PANEL_STEP_X(32);
int l = VIEWPORT_TEEPO_SHADE_START();
int m = VIEWPORT_TEEPO_SHADE_STEP(0xA);
int n = VIEWPORT_TEEPO_SHADE_END(0x191);
int p = VIEWPORT_CORNER_LEFT_X(0x30);
int q = VIEWPORT_CORNER_RIGHT_X(0x140);
int r = VIEWPORT_CLOUD_START();
int s = VIEWPORT_CLOUD_END(3);
int t = VIEWPORT_SE_PAN_DISTANCE(480);
void f(TActor* act) {
    int pan = 0;
    unsigned short sort = 0;
    VIEWPORT_VIGNETTE_FILL_MARGINS(0);
    VIEWPORT_ENDING_SNAPSHOT_MARGINS(0, 0x80);
    VIEWPORT_DISPATCH_UI_PANEL(dummy_fn);
    VIEWPORT_SE_TRANSITION_PAN(160, pan);
    VIEWPORT_GRID_ACTOR_SORT_OR_CULL(act, sort);
    (void)VIEWPORT_CELL_ROW_IN_RANGE(pan);
    (void)VIEWPORT_ACTOR_SORT_ROW_KEY(act, 0);
    (void)VIEWPORT_PILLAR_OFFSCREEN_X(pan);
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
    assert "int a = (400);" in tail
    assert "int b = (240);" in tail
    assert "int c = (384);" in tail
    assert "int d = (0x160);" in tail
    assert "int e = (25);" in tail
    assert "int g = (26);" in tail
    assert "int h = (SCREEN_WIDTH);" in tail
    assert "int j = (-170);" in tail
    assert "int k = (32);" in tail
    assert "int l = (0);" in tail
    assert "int m = (0xA);" in tail
    assert "int n = (0x191);" in tail
    assert "int p = (0x30);" in tail
    assert "int q = (0x140);" in tail
    assert "int r = (0);" in tail
    assert "int s = (3);" in tail
    assert "int t = (480);" in tail
    assert "(dummy_fn)();" in tail
    assert "DecompWs_" not in tail


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC",
)
@pytest.mark.parametrize(
    "extra_flags",
    [[], ["-fsanitize=undefined", "-fno-sanitize-recover=undefined"]],
)
def test_widescreen_screen_effects_coverage(
    tmp_path: Path, extra_flags: list[str]
) -> None:
    hook = tmp_path / "ws_hook.h"
    hook.write_text(VIEWPORT_HOOK)
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    binary = tmp_path / "ws_screen_effects"
    cmd = [
        "gcc",
        "-std=gnu90",
        "-O2",
        "-DTARGET_PSX=0",
        "-fwrapv",
        *extra_flags,
        "-include",
        str(hook),
        "-Iinclude",
        str(harness),
        "-lm",
        "-o",
        str(binary),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([binary], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr


def test_widescreen_screen_effect_sites_clean() -> None:
    # The GTE projects spell shadows from world units. Only screen effects grow with overscan.
    for source in (ROOT / "src/overlays/bmagic").rglob("*.[ch]"):
        text = source.read_text()
        if "RotTransPers" not in text:
            continue
        assert "!MATCHING" not in text, source
        for scaler in (
            "VIEWPORT_ARENA_RADIUS",
            "VIEWPORT_RING_MAX_RADIUS",
            "VIEWPORT_IRIS_OUTER_RADIUS",
            "VIEWPORT_MAX_MARGIN",
            "DecompWs_ScaleWidth",
        ):
            assert scaler not in text, source

    sites = [
        "src/overlays/scenario/scena08/00/scene_frame.c",
        "src/overlays/area/area080/13/area080_13.c",
        "src/overlays/area/area085/13/area085_13.c",
        "src/overlays/commu/commu02/08/fairy_casino.c",
        "src/overlays/scenario/scena17/00/scena17_00.c",
        "src/engine/area/map/area_cell_tiles.c",
        "src/engine/actor/task/actor_project_visible.c",
        "src/engine/area/map/area_sprite_draw.c",
        "src/overlays/area/shared/Area_WorldMapUpdateCloudsBody.inc.c",
        "src/overlays/area/shared/Area_WorldMapUpdateCloudPair.inc.c",
        "src/engine/ui/menu/menu_panel.c",
        "src/engine/ui/menu/ui_panel_mode.c",
        "src/engine/ui/menu/ui_panel_mode.c",
        "src/overlays/battle/battle/15/battle_menu_draw.c",
        "src/overlays/battle/battle/15/battle_attack_command.c",
        "src/overlays/battle/battle/15/battle_attack_command.c",
        "src/overlays/menu/shop/00/shop_panels.c",
        "src/overlays/menu/start/08/menu_start_panels.c",
        "src/overlays/menu/start/08/start_08.h",
        "src/overlays/area/area172/13/area172_13.c",
        "src/overlays/bmagic/magic225/03/temptation.c",
        "src/overlays/area/area142/13/area142_13.c",
        "src/overlays/scenario/sce15ef2/00/sce15ef2_00.c",
        "src/overlays/area/area060/13/area060_13.c",
        "src/overlays/area/area189/13/area189_13.c",
        "src/overlays/area/area102/13/area102_13.c",
        "src/engine/sound/sound.c",
        "src/overlays/area/area196/13/area196_13.c",
        "src/overlays/area/area199/13/area199_13.c",
        "src/overlays/battle/battle/03/battle_result.c",
        "src/overlays/battle/battle/15/battle_gene_menu.c",
        "src/overlays/commu/commu04/06/fairy_scene.c",
        "src/overlays/menu/bate/00/equip_windows.c",
        "src/overlays/menu/shisu/00/shisu_screen.c",
        "src/overlays/menu/shisu/00/shisu_toppings.c",
        "src/overlays/menu/shop/00/shop.c",
        "src/overlays/menu/shop/00/menu_skill_ink.c",
        "src/overlays/menu/start/08/menu_start.c",
        "src/overlays/menu/start/08/menu_start_items.c",
        "src/overlays/menu/start/08/menu_start_party.c",
        "src/overlays/menu/start/08/menu_start_skills.c",
    ]
    for rel in sites:
        text = (ROOT / rel).read_text()
        assert "hooks/viewport.h" in text, rel
        assert "!MATCHING" not in text, rel


def test_widescreen_viewport_completeness() -> None:
    expected = {
        "src/overlays/area/area196/13/area196_13.c": [
            "PORT(Area_DesertManmoDrawSweepColumns(size[i], shade[i]))",
            "column + 0x100 > HOOK_VIEWPORT_LEFT()",
            "column < HOOK_VIEWPORT_RIGHT()",
        ],
        "src/overlays/area/area199/13/area199_13.c": [
            "PORT(Area_DrawLightPillarExtraColumns(size[i], shade[i]))",
            "column + 0x100 > HOOK_VIEWPORT_LEFT()",
            "column < HOOK_VIEWPORT_RIGHT()",
        ],
        "src/overlays/battle/battle/03/battle_result.c": [
            "setWH(tile, HOOK_VIEWPORT_WIDTH() * 3, SCREEN_HEIGHT)",
        ],
        "src/overlays/battle/battle/15/battle_menu_draw.c": [
            "task->pos.vx -= VIEWPORT_PANEL_STEP_X(32)",
            "task->pos.vx < VIEWPORT_PANEL_OFF_LEFT(-0xC8)",
            "task->pos.vx = VIEWPORT_PANEL_OFF_LEFT(-0xC8)",
        ],
        "src/overlays/menu/shisu/00/shisu_toppings.c": [
            "g_UIPanelCurrent->pos.vx - VIEWPORT_PANEL_STEP_X(0x20)",
            "(s16)x < VIEWPORT_PANEL_OFF_LEFT(-200)",
            "g_UIPanelCurrent->pos.vx = VIEWPORT_PANEL_OFF_LEFT(-0xC8)",
        ],
        "src/overlays/menu/start/08/menu_start_panels.c": [
            "VIEWPORT_PANEL_OFF_LEFT(-180)",
            "VIEWPORT_PANEL_OFF_LEFT(-110)",
        ],
        "src/overlays/menu/bate/00/equip_windows.c": [
            "g_UIPanelTasks[0].pos.vx = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_UIPanelTasks[1].pos.vx               = VIEWPORT_PANEL_OFF_LEFT(-0xAA)",
        ],
        "src/overlays/commu/commu04/06/fairy_scene.c": [
            "g_UIPanelTasks[0].pos.vx    = VIEWPORT_PANEL_OFF_LEFT(-0xAA)",
        ],
        "src/overlays/menu/shop/00/shop.c": [
            "panel->pos.vx                 = VIEWPORT_PANEL_OFF_LEFT(MENU_PANEL_HIDDEN_X)",
            "g_UIPanelTasks[8].pos.vx                = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_UIPanelTasks[6].pos.vx         = VIEWPORT_PANEL_OFF_LEFT(-0x96)",
            "g_UIPanelTasks[7].pos.vx         = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_ShopSellPanelX    = VIEWPORT_PANEL_OFF_RIGHT()",
        ],
        "src/overlays/menu/shop/00/menu_skill_ink.c": [
            "g_UIPanelTasks[2].pos.vx          = VIEWPORT_PANEL_OFF_LEFT(-150)",
            "g_UIPanelTasks[3].pos.vx          = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_UIPanelTasks[4].pos.vx          = VIEWPORT_PANEL_OFF_LEFT(-170)",
            "g_MenuCommandPanelX = VIEWPORT_PANEL_OFF_LEFT(-0x96)",
            "g_ShopSkillPanelX      = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_MenuSubPanelX           = VIEWPORT_PANEL_OFF_LEFT(-0x64)",
            "g_MenuCommandPanelX         = VIEWPORT_PANEL_OFF_RIGHT()",
        ],
        "src/overlays/menu/shisu/00/shisu_screen.c": [
            "g_UIPanelTasks[3].pos.vx               = VIEWPORT_PANEL_OFF_LEFT(-0x78)",
        ],
        "src/overlays/menu/start/08/menu_start.c": [
            "panel->pos.vx         = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_UIPanelTasks[15].pos.vx         = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_StartAbilityPanelX              = VIEWPORT_PANEL_OFF_LEFT(-100)",
            "g_BattleListPanelX                = VIEWPORT_PANEL_OFF_LEFT(-100)",
        ],
        "src/overlays/menu/start/08/menu_start_items.c": [
            "g_StartItemPanelX                                           = VIEWPORT_PANEL_OFF_LEFT(-0xC8)",
            "g_UIPanelTasks[14].pos.vx         = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_StartItemPanel.pos.vx       = VIEWPORT_PANEL_OFF_RIGHT()",
        ],
        "src/overlays/menu/start/08/menu_start_party.c": [
            "panel->pos.vx            = (col - 1) * 0x4B + VIEWPORT_PANEL_OFF_RIGHT()",
            "g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vx = VIEWPORT_PANEL_OFF_RIGHT()",
            "offset = VIEWPORT_PANEL_OFF_LEFT(-0x96)",
        ],
        "src/overlays/menu/start/08/menu_start_skills.c": [
            "panel->pos.vx               = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_StartAbilityPanelX   = VIEWPORT_PANEL_OFF_RIGHT()",
            "g_UIPanelTasks[17].pos.vx        = VIEWPORT_PANEL_OFF_RIGHT()",
        ],
        "src/overlays/battle/battle/15/battle_attack_command.c": [
            "g_UIPanelTasks[16].pos.vx = VIEWPORT_PANEL_OFF_LEFT(-200)",
            "panel->pos.vx       = VIEWPORT_PANEL_OFF_LEFT(-0xAA)",
            "g_UIPanelTasks[18].pos.vx               = VIEWPORT_PANEL_OFF_LEFT(-0xAA)",
        ],
        "src/overlays/battle/battle/15/battle_gene_menu.c": [
            "g_UIPanelTasks[21].pos.vx             = VIEWPORT_PANEL_OFF_RIGHT() + 2",
            "g_UIPanelTasks[21].pos.vx = VIEWPORT_PANEL_OFF_RIGHT() + 2",
            "g_UIPanelTasks[18].pos.vx                                      = VIEWPORT_PANEL_OFF_LEFT(-0xA5)",
            "g_UIPanelTasks[19].pos.vx                                      = VIEWPORT_PANEL_OFF_RIGHT() + 0x1B",
            "g_UIPanelTasks[21].pos.vx             = VIEWPORT_PANEL_OFF_LEFT(-190)",
            "g_UIPanelTasks[19].pos.vx            = VIEWPORT_PANEL_OFF_RIGHT() + 0x1B",
        ],
    }
    for rel, needles in expected.items():
        text = (ROOT / rel).read_text()
        for needle in needles:
            assert needle in text, (rel, needle)
