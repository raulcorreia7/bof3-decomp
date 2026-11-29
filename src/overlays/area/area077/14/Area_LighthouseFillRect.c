#include "area077_14.h"

/* func_801F3BC4 */
MATCH void Area_LighthouseFillRect(s16 x, s16 y, s16 w, s16 h) {
    TILE* tile = (TILE*)g_GfxPrimCursor;

    SetTile(tile);
    SetSemiTrans(tile, 1);
    tile->r0 = D_801F6B6C;
    tile->g0 = D_801F6B70;
    setXY0(tile, x, y);
    setWH(tile, w, h);
    tile->b0 = D_801F6B74;
    GFX_AddPrim(GFX_LAYER_UI, 16);
}
