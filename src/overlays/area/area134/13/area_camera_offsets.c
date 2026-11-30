/* area134: code that recurs in other area overlays. */
#include "area134_13.h"

MATCH void func_801F5114(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((u8*)g_Game.members);
    index     = g_PartyFieldOrder[0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = D_801F5724[0x150u + index];
    result    = Actor_ClaimSlot(4, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work               = SELF(Actor);
        work->param.unk_0B = result;
    }
}

MATCH void Area_AddCameraOffsetX2(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX + 2;
}

MATCH void Area_SubCameraOffsetX2(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX - 2;
}

#include "overlays/area/shared/Area_ResetCameraOffsetX.h"

MATCH void func_801F5200(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((u8*)g_Game.members);
    index     = g_PartyFieldOrder[0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = D_801F5724[0x144u + index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work               = SELF(Actor);
        work->param.unk_0B = result;
    }
}

MATCH void func_801F5280(void) {
    u16 count_;

    count_                   = g_AreaCameraOffsetY;
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = (count_ + 8);
}

MATCH void func_801F52A8(void) {
    u16 count_;

    count_                   = g_AreaCameraOffsetY;
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = (count_ - 8);
}

MATCH void func_801F52D0(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(1, 3);
}

MATCH void func_801F5350(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(2, 3);
}

#include "overlays/area/shared/Area_ResetCameraOffsetY.h"

MATCH void func_801F53EC(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(1, 1);
}

MATCH void func_801F546C(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(2, 1);
}

MATCH void func_801F54EC(void) {
    Area_SpawnActorAtFocus();
}

MATCH void func_801F557C(void) {
    Area_SpawnActorAtFocus();
}

MATCH void func_801F560C(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = 1;
        slot->type         = 0x93;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}

MATCH void func_801F5698(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = 1;
        slot->type         = 0x99;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}
