/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area033_13.h"
#include "menu/save_data.h"

/* func_801F3FF8 */
MATCH void Area_WorldMapDrawHUD(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_APPEND_ACTOR_PRIMITIVES | AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x, y, 4);
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x + 0x80, y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (u8*)(D_80010008 + 0x80010000u));
}

/* func_801F40AC */
MATCH static void Area_UpdateMode_801F40AC(void) {
    SYS_DISPATCH_BYTE(D_801F5010, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F4500 */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

MATCH static void func_801F4544(void) {
    u8* scratch;
    s32 row_offset;
    s32 map_offset;

    if (g_SaveData.characters[0].character_id == CHAR_ID_RYU_PAJAMAS || (g_ScenarioState.flags_01 & 0x1) != 0) {
        Actor_Clear();
        return;
    }
    WorldMap_FindRegion();
    Area_SceneSelectRecord(0x205);

    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();

    scratch                                                  = SELF(u8);
    row_offset                                               = scratch[0x0B] * 4;
    map_offset                                               = D_801F4CC8[1 + row_offset] * g_AreaMapBundle.width;
    *(g_AreaCellCodes + map_offset + D_801F4CC8[row_offset]) = 0xA0;
    Script_Select(0);
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
