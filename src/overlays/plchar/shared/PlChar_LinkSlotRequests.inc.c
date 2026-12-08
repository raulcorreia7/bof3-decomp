/* Launches the facing probe from a free actor slot once the script reaches CHAR_LAUNCH_SCRIPT_PC. */
/* func_801CE820 (plp567, plp578), func_801CEA3C (plp457), func_801CF018 (plp257), func_801CF548 (plp056), func_801CF91C (plp015), func_801CFD40 (plp025) */
MATCH void PlChar_ClaimLinkSlot(void) {
    Script_AnimStepLoop();
    if (SELF(Actor)->script_pc == CHAR_LAUNCH_SCRIPT_PC) {
        SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
        if (SELF(Actor)->param.actor_slot != GAME_NONE) {
            g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = ACTOR_TYPE_FACING_CHECK;
        }
        /* FAKE: retail reads SND_SEPlay as void(s32). */
        ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + 0x100);
        SELF(Actor)->option_flags = 0;
        SELF(Actor)->header.step++;
    }
}

/* Answers the character's script request once ready. */
/* func_801CE92C (plp567, plp578), func_801CEB48 (plp457), func_801CF124 (plp257), func_801CF654 (plp056), func_801CFA28 (plp015), func_801CFE4C (plp025) */
MATCH void PlChar_PollScriptRequest(void) {
    if (SELF(Actor)->option_flags != 0) {
        if (Script_AnimStepOnce() & BYTE_MASK) {
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->option_flags = 0;
        }
    } else if ((Script_AnimStepOnce() & BYTE_MASK) &&
               (g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags == 0)) {
        SELF(Actor)->rotation              = 0;
        g_Game.current->u.field.mode.value = 0;
    }
}
