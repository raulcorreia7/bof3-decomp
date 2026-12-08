/* The screen slide and area update shared by the area overlays. */
#include "area139_13.h"

#include "overlays/area/shared/Area_SlideScreenUp.inc.c"

#include "overlays/area/shared/Area_FloorQuad.inc.c"

/* Draws the area139 floor quad: the cell primitive, the four corner vectors the GTE projects and
 * the tile words, then the next frame's cell primitive. */
/* func_801F3F84 */
MATCH void Area_Update(void) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) - ((u16)SELF(Actor)->screen_y - 0x40);
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - ((u16)SELF(Actor)->screen_y + 0x40);
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7) + ((u16)SELF(Actor)->screen_y + 0x40);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y - 0x40);
    }
    x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 + 0x40;
    g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 + 0x180;
    x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 + 0x40;
    g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 + 0x180;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad((SELF(Actor)->direction << 21) | AREA_FLOOR_QUAD_PART | (s16)SELF(Actor)->screen_x, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(POLY_FT4));
}
