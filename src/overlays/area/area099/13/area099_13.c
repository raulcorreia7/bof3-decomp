/* area099: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area099_13.h"

MATCH static void func_801F2C08(void) {
    u16 value;

    g_AreaCameraOffsetZ      = value;
    g_AreaCameraRefreshCount = 2;
}

#include "overlays/area/shared/Area_ResetCameraOffsetZ.h"

/* func_801F2C40 */
MATCH void Area_StartTurnScript(void) {
    u8 slot;

    if (!(SELF(Actor)->direction & 0x1)) {
        SELF(Actor)->direction = (SELF(Actor)->direction - 1) & 0x7;
    }
    /* FAKE: retail reads SND_SEPlay as void(s32). */
    ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + 0x100);
    Script_Request(((SELF(Actor)->direction - 1) / 2) + 0x42);
    g_Game.current->u.field.flags |= 0x40;
    slot                          = Actor_FindFreeSpawned();
    SELF(Actor)->param.actor_slot = slot;
    if (SELF(Actor)->param.actor_slot != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0x1B;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2D68 */
MATCH static void Area_RiseRun(void) {
    SYS_DISPATCH_BYTE(g_AreaRiseHandlers, SELF(Actor)->work[1]);
}

/* func_801F2DAC */
MATCH void Area_RiseStart(void) {
    SELF(Actor)->counter = 0x48;
    SELF(Actor)->work[1] = 1;
    g_CurrentActor->unk_7E -= 2;
}

/* func_801F2DEC */
MATCH void Area_RiseStep(void) {
    Actor* actor;

    actor = SELF(Actor);
    if (actor->counter != 0) {
        actor->pos.y.fixed -= D_801F4990[actor->counter & 0xF] << 11;
        actor->counter--;
        g_CurrentActor->unk_7E -= 2;
    } else {
        actor->work[1] = 0;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2E58 */
MATCH static void Area_HopRun(void) {
    SYS_DISPATCH_BYTE(g_AreaHopHandlers, SELF(Actor)->work[1]);
}

/* Loader-verified payload id: 52 + area. */
u32 g_AreaModuleId = 151;

/* Header strings and their alignment bytes. */
u8 D_801F2C04[4] = {
    0x00,
    0xFF,
    0x02,
    0x24,
};
