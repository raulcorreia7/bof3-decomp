/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area033_13.h"

MATCH void func_801F3FF8(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_APPEND_ACTOR_PRIMITIVES | AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x, y, 4);
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x + 0x80, y, 5);
    UI_TextDraw(x + 4, y + 4, 0, TEXT_LENGTH_MAX, (u8*)(D_80010008 + 0x80010000u));
}

/* func_801F40AC */
MATCH void Area_RunMode_801F40AC(void) {
    SYS_DISPATCH_BYTE(D_801F5010, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SpawnFlock.h"

#include "overlays/area/shared/Actor_StartFlying.h"

/* Moves the actor along its flight path. */
/* func_801F445C */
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

/* func_801F4500 */
MATCH void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(D_801F5034, SELF(Actor)->header.mode);
}

MATCH void func_801F4544(void) {
    Actor* scratch;
    s32    row_offset;
    s32    map_offset;

    if (g_Characters[0].character_id == 9 || (g_ScenarioState.flags_01 & 0x1) != 0) {
        Actor_Clear();
        return;
    }
    WorldMap_FindRegion();
    Area_SceneSelectRecord(0x205);

    SELF(Actor)->unk_48       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();

    scratch                                                  = SELF(Actor);
    row_offset                                               = scratch->param.unk_0B * 4;
    map_offset                                               = D_801F4CC8[1 + row_offset] * g_AreaMapBundle.width;
    *(g_AreaCellCodes + map_offset + D_801F4CC8[row_offset]) = 0xA0;
    Script_Select(0);
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.h"

#include "overlays/area/shared/WorldMap_UpdateClouds.h"
