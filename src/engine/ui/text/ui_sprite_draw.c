/* The sprite rectangle and the sprite draw runs. */
#include "engine/game/00/game_00.h"
#include "hooks/text.h"

/* func_801AF270 */
MATCH UvRect* UI_SpriteGetRect(u8 sprite_id, u8 flags) {
    if (flags & BYTE_MASK)
        return &g_UISpriteRects832[sprite_id & BYTE_MASK];
    return &g_UISpriteRects896[sprite_id & BYTE_MASK];
}

/* Sets no draw mode: the sprite uses the page its caller set with UI_SpriteDrawRun (832, 256 when flags bit 0 is set, else 896, 256). */
/* func_801AF2A0 */
MATCH void UI_SpriteDraw(s16 x, s16 y, u8 sprite_id, u8 flags) {
    UvRect* rect;
    SPRT*   sprt;

    rect = UI_SpriteGetRect(sprite_id, flags & 0x1);
    HOOK_TEXT_SPRITE(x, y, sprite_id, flags, rect);
    sprt = GFX_CURSOR(SPRT);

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

    PSX_SET_NEUTRAL_RGB(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801AF390 */
MATCH void UI_SpriteDrawRun(s16 base_x, s16 base_y, const SpriteRunPart* run, u8 flags) {
    s16 x;
    s16 y;
    u16 shift;
    u8  id;
    s32 tpage;

    tpage = 832;
    if (!(flags & 0x1)) {
        tpage = 896;
    }
    shift = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, tpage, 256);
    GFX_AddDrawMode(shift);

    id = run->sprite_id;
    if (id == GAME_NONE) {
        return;
    }
    for (;;) {
        x = base_x + (Shl32(run->dx, 3));
        y = base_y + (Shl32(run->dy, 3));
        UI_SpriteDraw(x, y, id, flags);
        run++;
        id = run->sprite_id;
        if (id == SPRITE_RUN_END) {
            break;
        }
    }
}
