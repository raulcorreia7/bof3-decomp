/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area152_13.h"

#include "shared/Area_DrawHUDBanner.h"

/* func_801F4038 */
MATCH static void Area_RunMode_801F4038(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x1BC, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SpawnFlock.h"

#include "overlays/area/shared/Actor_StartFlying.h"

/* Moves the actor along its flight path. */
/* func_801F43E8 */
MATCH void Actor_Fly(void) {
    Actor* scratch;
    u8*    work;

    scratch = SELF(Actor);
    if (scratch->param.unk_0B != 0) {
        if ((scratch->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
            Actor_Clear();
            return;
        }
    } else if ((scratch->header.flags & ACTOR_FLAG_OFFSCREEN) == 0) {
        scratch->param.unk_0B = 1;
    }

    work = SELF(u8);
    *(s32*)(work + 0x34) += *(s32*)(work + 0x0C);
    *(s32*)(work + 0x38) += *(s32*)(work + 0x10);
    Script_AnimStepLoop();
    Area_AddGridActor();
}

/* func_801F448C */
MATCH static void Area_RunMode_801F448C(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x1E0, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

MATCH static void func_801F44D0(void) {
    s32 row_offset;
    s32 map_offset;

    if (g_Characters[CHAR_INDEX_RYU].character_id == CHAR_ID_RYU_PAJAMAS || (g_ScenarioState.flags_01 & 0x1)) {
        Actor_Clear();
        return;
    }
    WorldMap_FindRegion();
    Area_SceneSelectRecord(0x205);

    SELF(Actor)->unk_48       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();

    row_offset                                               = SELF(Actor)->param.unk_0B * 4;
    map_offset                                               = D_801F4C48[1 + row_offset] * MEM(u8, 0x80104000);
    *(g_AreaCellCodes + map_offset + D_801F4C48[row_offset]) = 0xA0;
    Script_Select(0);
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.h"

#include "overlays/area/shared/WorldMap_UpdateClouds.h"
