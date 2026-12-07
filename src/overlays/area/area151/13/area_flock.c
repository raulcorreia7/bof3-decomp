/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area151_13.h"
#include "menu/save_data.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F40E4 */
MATCH static void Area_UpdateMode_801F40E4(void) {
    SYS_DISPATCH_BYTE(D_801F54D8, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4538 */
MATCH static void Area_UpdateMode_801F4538(void) {
    SYS_DISPATCH_BYTE(D_801F54FC, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
MATCH static void func_801F457C(void) {
    s32 row_offset;
    s32 map_offset;

    if (g_SaveData.characters[CHAR_INDEX_RYU].character_id == CHAR_ID_RYU_PAJAMAS || (g_ScenarioState.flags_01 & 0x1)) {
        Actor_Clear();
        return;
    }
    WorldMap_FindRegion();
    Area_SceneSelectRecord(0x205);

    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();

    row_offset                                               = SELF(Actor)->param.value * 4;
    map_offset                                               = D_801F4D05[row_offset] * g_AreaMapBundle.width;
    *(g_AreaCellCodes + map_offset + D_801F4D04[row_offset]) = 0xA0;
    Script_Select(0);
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
