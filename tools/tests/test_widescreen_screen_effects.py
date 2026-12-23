"""Verify widescreen screen-effect macros for retail identity and wide coverage."""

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
"""

HARNESS = r"""
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#define SCREEN_WIDTH       320
#define SCREEN_HEIGHT      240
#define SCREEN_HALF_WIDTH  160
#define SCREEN_HALF_HEIGHT 120
#define GFX_LAYER_UI       0
#define GFX_LAYER_EFFECT_FRONT 1

typedef struct {
    int16_t x0, y0;
    int16_t w, h;
    uint8_t r0, g0, b0;
    int     semi;
} TILE;

#define SetTile(p)                  memset((p), 0, sizeof(*(p)))
#define SetSemiTrans(p, v)          ((p)->semi = (v))
#define PSX_SET_SEMI_TRANSPARENT(p) ((p)->semi = 1)
#define setXY0(p, x, y)             ((p)->x0 = (int16_t)(x), (p)->y0 = (int16_t)(y))
#define setWH(p, ww, hh)            ((p)->w = (int16_t)(ww), (p)->h = (int16_t)(hh))
#define setRGB0(p, r, g, b)         ((p)->r0 = (uint8_t)(r), (p)->g0 = (uint8_t)(g), (p)->b0 = (uint8_t)(b))

static TILE s_tiles[8];
static int  s_tile_count;
static int  s_tile_layers[8];
int         s_ws_left;
int         s_ws_right;

#define GFX_CURSOR(type)       (&s_tiles[s_tile_count])
#define GFX_AddPrim(layer, sz) ((void)(sz), s_tile_layers[s_tile_count++] = (layer))

#include "hooks/viewport.h"

static void SetViewport(int left, int right) {
    s_ws_left    = left;
    s_ws_right   = right;
    s_tile_count = 0;
    memset(s_tiles, 0, sizeof(s_tiles));
    memset(s_tile_layers, 0, sizeof(s_tile_layers));
}

static int InsideHexadecagonEllipse(double x, double y, double rx, double ry) {
    double dx = (x - (double)SCREEN_HALF_WIDTH) / rx;
    double dy = (y - (double)SCREEN_HALF_HEIGHT) / ry;
    /* Inscribed 16-gon chord midpoint shrinks radius by cos(pi / 16). */
    double chord = cos(3.14159265358979323846 / 16.0);
    return (dx * dx + dy * dy) <= (chord * chord);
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
        int left   = cases[i][0];
        int right  = cases[i][1];
        int margin = -left > (right - SCREEN_WIDTH) ? -left : (right - SCREEN_WIDTH);
        int rx;
        int init_x;
        int iris_r;

        SetViewport(left, right);

        /* 1. Mine vignette covers all 4 corners strictly inside the 16-gon ring. */
        rx     = DECOMP_WS_VIGNETTE_OUTER_RX();
        init_x = DECOMP_WS_VIGNETTE_INIT_OUTER_X();
        assert(init_x == SCREEN_HALF_WIDTH + rx);
        assert(InsideHexadecagonEllipse((double)left, 0.0, (double)rx, 180.0));
        assert(InsideHexadecagonEllipse((double)right, 0.0, (double)rx, 180.0));
        assert(InsideHexadecagonEllipse((double)left, (double)SCREEN_HEIGHT, (double)rx, 180.0));
        assert(InsideHexadecagonEllipse((double)right, (double)SCREEN_HEIGHT, (double)rx, 180.0));
        DECOMP_WS_VIGNETTE_FILL_MARGINS(GFX_LAYER_UI);
        assert(s_tile_count == 0);

        /* 2. Contest ring max radius expands by 2 * margin. */
        assert(DECOMP_WS_RING_MAX_RADIUS(384) == 384 + margin * 2);

        /* 3. Arena disc/ring scaling keeps 0 at 0 and scales large discs proportionally. */
        assert(DECOMP_WS_ARENA_RADIUS(0) == 0);
        assert(DECOMP_WS_ARENA_RADIUS(0x160) >= (0x160 * (right - left)) / SCREEN_WIDTH);
        assert(DECOMP_WS_ARENA_RADIUS(0x120) >= (0x120 * (right - left)) / SCREEN_WIDTH);

        /* 4. Ending iris outer skirt scales and stays inside s16 after >> 6. */
        iris_r = DECOMP_WS_IRIS_OUTER_RADIUS(25);
        assert(iris_r >= (25 * (right - left)) / SCREEN_WIDTH);
        assert((4096 * iris_r) >> 6 <= 32767);

        /* 5. Ending snapshot fills side margins only when opaque and widescreen. */
        s_tile_count = 0;
        DECOMP_WS_ENDING_SNAPSHOT_MARGINS(1, 0x80);
        assert(s_tile_count == 0);
        DECOMP_WS_ENDING_SNAPSHOT_MARGINS(0, 0x80);
        if (margin == 0) {
            assert(s_tile_count == 0);
        } else {
            assert(s_tile_count == 2);
            assert(s_tile_layers[0] == GFX_LAYER_EFFECT_FRONT);
            assert(s_tiles[0].semi == 0 && s_tiles[0].x0 == left && s_tiles[0].w == -left);
            assert(s_tiles[0].r0 == 0 && s_tiles[0].g0 == 0 && s_tiles[0].b0 == 0);
            assert(s_tile_layers[1] == GFX_LAYER_EFFECT_FRONT);
            assert(s_tiles[1].semi == 0 && s_tiles[1].x0 == SCREEN_WIDTH && s_tiles[1].w == right - SCREEN_WIDTH);
        }
    }

    /* 6. Extreme asymmetric viewport stays fully covered by the widened 16-gon ring. */
    SetViewport(-360, 680);
    DECOMP_WS_VIGNETTE_FILL_MARGINS(GFX_LAYER_UI);
    assert(s_tile_count == 0);
    SetViewport(-500, 320);
    assert(InsideHexadecagonEllipse(-500.0, 0.0, (double)DECOMP_WS_VIGNETTE_OUTER_RX(), 180.0));
    assert(InsideHexadecagonEllipse(-500.0, (double)SCREEN_HEIGHT, (double)DECOMP_WS_VIGNETTE_OUTER_RX(), 180.0));
    DECOMP_WS_VIGNETTE_FILL_MARGINS(GFX_LAYER_UI);
    assert(s_tile_count == 0);

    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("gcc"), reason="requires GCC")
def test_widescreen_screen_effects_matching_identity() -> None:
    snippet = """
#include "hooks/viewport.h"
int a = DECOMP_WS_VIGNETTE_INIT_OUTER_X();
int b = DECOMP_WS_VIGNETTE_OUTER_RX();
int c = DECOMP_WS_RING_MAX_RADIUS(384);
int d = DECOMP_WS_ARENA_RADIUS(0x160);
int e = DECOMP_WS_IRIS_OUTER_RADIUS(25);
void f(void) {
    DECOMP_WS_VIGNETTE_FILL_MARGINS(0);
    DECOMP_WS_ENDING_SNAPSHOT_MARGINS(0, 0x80);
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
    assert "((void)0);" in tail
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
    sites = [
        "src/overlays/scenario/scena08/00/scene_frame.c",
        "src/overlays/area/area080/13/area080_13.c",
        "src/overlays/area/area085/13/area085_13.c",
        "src/overlays/bmagic/shared/dome.h",
        "src/overlays/bmagic/shared/BMagic_RingDraw.inc.c",
        "src/overlays/bmagic/shared/BMagic_DrawDiscs.inc.c",
        "src/overlays/bmagic/shared/BMagic_DarkRingQuads.inc.c",
        "src/overlays/bmagic/shared/BMagic_DrawSubDisc.inc.c",
        "src/overlays/commu/commu02/08/fairy_casino.c",
        "src/overlays/scenario/scena17/00/scena17_00.c",
    ]
    for rel in sites:
        text = (ROOT / rel).read_text()
        assert "hooks/viewport.h" in text, rel
        assert "!MATCHING" not in text, rel
