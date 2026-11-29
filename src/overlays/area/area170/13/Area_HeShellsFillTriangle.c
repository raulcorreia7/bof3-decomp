#include "area170_13.h"

/* func_801F3698 */
MATCH void Area_HeShellsFillTriangle(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2, u8 r, u8 g, u8 b, u8 semi_trans) {
    POLY_F3* prim;

    prim = (POLY_F3*)g_GfxPrimCursor;
    SetPolyF3(prim);
    SetSemiTrans(prim, semi_trans);
    setXY2(prim, x0, y0, x1, y1);
    prim->x2 = x2;
    prim->y2 = y2;
    setRGB0(prim, r, g, b);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F3));
}
