/* Counts the character's spawn down and releases its actor slot; every change must verify every plchar image that includes it. */
/* func_801CEFD0 (plp678), func_801CF1EC (plp467), func_801CF5CC (plp567), func_801CF7C8 (plp267), func_801D00CC (plp016), func_801D02F4 (plp056), func_801D04F0 (plp026) */
MATCH void PlChar_ReleaseSpawnedActor(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Script_Request(SELF(Actor)->direction);
        SELF(Actor)->vars[0] = FACING_UP_RIGHT;
        return;
    }
    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->counter--;
        if (SELF(Actor)->counter == 0) {
            /* FAKE: retail reads SND_SEPlay as void(s32). */
            ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + EMI_SE_ID(SND_BANK_COMMON, 0));
            g_SpawnedActors[SELF(Actor)->param.actor_slot].direction = SELF(Actor)->direction;
            if (SELF(Actor)->option_flags == 0) {
                SELF(Actor)->option_flags = ACTOR_OPT_HIDDEN_ON_SPAWN;
            }
            g_SpawnedActors[SELF(Actor)->param.actor_slot].counter = SELF(Actor)->option_flags;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));
        }
    }
}

/* Clears the probe-slot reference at the work byte +0x2B and the panel mode byte in the game state record once the actor slot at the work byte +0x0B is unused (its use flag is clear or its byte +0x01 is set) and the area camera is not moving, then runs Script_AnimStepLoop. */
/* func_801D0204 (plp016), func_801D0628 (plp026), func_801D042C (plp056), func_801CF900 (plp267), func_801CF324
   (plp467), func_801CF704 (plp567), func_801CF108 (plp678) */
MATCH void PlChar_ClearModeIfUnused(void) {
    Actor* work = SELF(Actor);

    if ((g_SpawnedActors[work->param.actor_slot].header.flags == 0 ||
         g_SpawnedActors[work->param.actor_slot].header.mode == 1) &&
        g_AreaCameraMoving == 0) {
        work->rotation                     = 0;
        g_Game.current->u.field.mode.value = 0;
    }
    Script_AnimStepLoop();
}
