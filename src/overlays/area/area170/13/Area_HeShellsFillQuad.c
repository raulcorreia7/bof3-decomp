#include "area170_13.h"

/* func_801F3594 */
MATCH void Area_HeShellsFillQuad(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2, s16 x3, s16 y3, u8 r, u8 g, u8 b, u8 semi_trans) {
    POLY_F4* prim;

    prim = (POLY_F4*)g_GfxPrimCursor;
    SetPolyF4(prim);
    SetSemiTrans(prim, semi_trans);
    setXY4(prim, x0, y0, x1, y1, x2, y2, x3, y3);
    setRGB0(prim, r, g, b);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F4));
}
