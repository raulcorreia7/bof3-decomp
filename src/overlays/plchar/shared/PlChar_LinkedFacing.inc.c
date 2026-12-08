/* Updates the linked actor facing after the timer expires. Check every including image after changes. */
/* func_801CEFCC (plp349), func_801CFCF4 (plp034) */
MATCH void PlChar_UpdateLinkedFacing(void) {
    u8 timer;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        Script_Request(SELF(Actor)->direction);
        SELF(Actor)->vars[0] = 2;
        return;
    }
    timer = SELF(Actor)->counter;
    if (timer != 0) {
        SELF(Actor)->counter = timer - 1;
        if (SELF(Actor)->counter == 0) {
            g_SpawnedActors[SELF(Actor)->param.actor_slot].direction = SELF(Actor)->direction;
            if (SELF(Actor)->option_flags == 0) {
                SELF(Actor)->option_flags = ACTOR_OPT_HIDDEN_ON_SPAWN;
            }
            g_SpawnedActors[SELF(Actor)->param.actor_slot].counter = SELF(Actor)->option_flags;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));
        }
    }
}

/* Clears the panel mode byte when the actor slot is unused and the camera is not moving. */
/* func_801CF0EC (plp349), func_801CFE14 (plp034) */
MATCH void PlChar_ClearPanelModeIfUnused(void) {
    if ((g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags == 0 ||
         g_SpawnedActors[SELF(Actor)->param.actor_slot].header.mode == 1) &&
        g_AreaCameraMoving == 0) {
        g_Game.current->u.field.mode.value = 0;
    }
    Script_AnimStepLoop();
}
