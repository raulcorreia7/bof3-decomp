/* The sprite rectangle and the sprite draw runs. */
#include "engine/game/00/game_00.h"

/* func_801AF270 */
MATCH UvRect* UI_SpriteGetRect(u8 sprite_id, u8 flags) {
    if (flags & BYTE_MASK)
        return &D_801CCF7C[sprite_id & BYTE_MASK];
    return &D_801CCE84[sprite_id & BYTE_MASK];
}

/* Sets no draw mode: the sprite uses the page its caller set with UI_SpriteDrawRun (832, 256 when flags bit 0 is set, else 896, 256). */
MATCH void UI_SpriteDraw(s16 x, s16 y, u8 sprite_id, u8 flags) {
    UvRect* rect;
    SPRT*   sprt;

    rect = UI_SpriteGetRect(sprite_id, flags & 0x1);
    sprt = (SPRT*)g_GfxPrimCursor;

    SetSprt(sprt);
    SetSemiTrans(sprt, 0);

    setXY0(sprt, x, y);

    setUV0(sprt, rect->u, rect->v);
    setWH(sprt, rect->w, rect->h);

    if (!(flags & 0x2)) {
        setClut(sprt, 176, STAGE_PALETTE_Y + 1);
    } else {
        setClut(sprt, 128, STAGE_PALETTE_Y + 2);
    }

    setRGB0(sprt, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

MATCH void UI_SpriteDrawRun(s16 base_x, s16 base_y, const u8* record_table, u8 flags) {
    s16       x;
    s16       y;
    u16       shift;
    u8        id;
    const u8* rec;
    u8        terminator;
    int       tpage;

    tpage = 832;
    if (!(flags & 0x1)) {
        tpage = 896;
    }
    shift = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, tpage, 256);
    GFX_AddDrawMode(shift);

    id = record_table[2];
    if (id == GAME_NONE) {
        return;
    }
    terminator = 0xFF;
    rec        = record_table + 2;
    for (;;) {
        shift = 0x15;
        x     = base_x + ((record_table[0] << 24) >> shift);
        y     = base_y + ((rec[-1] << 24) >> shift);
        UI_SpriteDraw(x, y, id, flags);
        rec += 3;
        id = rec[0];
        record_table += 3;
        if (id == terminator) {
            break;
        }
    }
}
