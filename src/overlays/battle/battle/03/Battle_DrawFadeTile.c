#define Battle_DrawFadeTile func_801D99AC_decl_guard
#include "battle_03.h"
#undef Battle_DrawFadeTile

/* func_801D99AC */
MATCH void Battle_DrawFadeTile(s16 x, s16 y, u8 size_index) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    setXY0(tile, x, y);
    *(u16*)&tile->w = D_801EAE50[size_index * 2];
    *(u16*)&tile->h = D_801EAE52[size_index * 2];
    setRGB0(tile, SP_REF(u8, 0), SP_REF(u8, 1), SP_REF(u8, 2));
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}
