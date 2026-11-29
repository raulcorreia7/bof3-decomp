/* NOTE: measurement guard only. Landing needs
 * `void Battle_DrawStatLabel(s32 x, s32 y, s32 label);` in battle_03.h:312
 * and this guard removed. */
#define Battle_DrawStatLabel func_801DA078_decl_guard
#include "battle_03.h"
#undef Battle_DrawStatLabel

/* func_801DA078 */
MATCH void Battle_DrawStatLabel(s32 x, s32 y, s32 label) {
    SPRT* sprite;
    s32   texture_u;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    texture_u = (label & BYTE_MASK) << 4;
    sprite    = (SPRT*)g_GfxPrimCursor;
    setWH(sprite, 16, 8);
    sprite->clut = STAGE_PALETTE_CLUT;
    setRGB0(sprite, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    sprite->v0 = 216;
    sprite->u0 = texture_u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}
