/* area039: one source file; the bytes show no boundary inside this image. */
#include "area039_13.h"

/* func_801F2C04 */
MATCH static s32 Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F4C10, SELF(Actor)->vars[1]);
}

MATCH void func_801F2C48(void) {
    SELF(Actor)->counter = 0x40;
    SELF(Actor)->vars[1] = 1;
    g_CurrentActor->unk_7E -= 2;
}

MATCH void func_801F2C88(void) {
    Actor* actor;

    actor = SELF(Actor);
    if (actor->counter != 0) {
        actor->pos.x.fixed += ((s8*)(D_801F4C10 + 8))[actor->counter & 0xF] << 11;
        actor->pos.y.fixed -= ((s8*)(D_801F4C10 + 8))[actor->counter & 0xF] << 11;
        actor->counter -= 1;
        g_CurrentActor->unk_7E -= 2;
    } else {
        actor->vars[1] = 0;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SetCameraZOffset.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetZ.inc.c"

MATCH static void func_801F2D54(void) {
    s32 slot = Actor_FindFreeSpawned() & BYTE_MASK;

    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x36;
        g_SpawnedActors[slot].layer        = 0;
    } else {
        g_CurrentActor->unk_7E -= 2;
    }
}

/* func_801F2DE4 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(67, 54, 0);
    Area_CellSetCode(68, 54, 0);
}

/* func_801F2E1C */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(88, 13, 0x51);
    Area_CellSetCode(89, 13, 0x51);
}

/* func_801F2E54 */
MATCH static void Area_SetCellCodes_801F2E54(void) {
    Area_CellSetCode(88, 13, 0x50);
    Area_CellSetCode(89, 13, 0x50);
}

/* func_801F2E8C */
MATCH static void Area_DoNothing(void) {
}

/* func_801F2E94 */
MATCH static void Area_DoNothing_801F2E94(void) {
}

/* func_801F2E9C */
MATCH static void Area_PauseBGM(void) {
    SND_BGMPause(g_SndBGMId);
}

/* func_801F2EC4 */
MATCH static void Area_PlayMusic(void) {
    SND_BGMPlay(0xA3, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
}

/* func_801F2EEC */
MATCH static void Area_LockScroll(void) {
    g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
}

/* func_801F2F0C */
MATCH static void Area_GivePassport(void) {
    s32 index;
    u8* item;

    item  = g_VitalItemIds;
    index = 0;
    do {
        if (*item == 0xE) {
            *item = 4;
            return;
        }
        index += 1;
        item += 1;
    } while ((index & BYTE_MASK) < 0x20U);
    Item_VitalAdd(VITAL_ITEM_PASSPORT);
}

/* func_801F2F68 */
MATCH static void Area_FadeOutMusic(void) {
    SND_SeqFadeOut(0U, 0, 4, 30);
}

MATCH static void func_801F2F94(void) {
    if (g_PartyFieldOrder[0] == CHAR_ID_REI) {
        g_ScriptVars[1] = 0;
        return;
    }
    g_ScriptVars[1] = 1;
}
