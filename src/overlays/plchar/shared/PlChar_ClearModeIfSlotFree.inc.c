/* Clears the panel mode byte in the game state record once the actor slot at the work byte +0x0B is free, then runs Script_AnimStepLoop. */
/* func_801CF494 (plp012, plp015, plp016), func_801CF5E4 (plp478), func_801CF9C4 (plp578), func_801CFBC0 (plp278), func_801D0470 (plp678) */
MATCH void PlChar_ClearModeIfSlotFree(void) {
    if (g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags == 0) {
        g_Game.current->u.field.mode.value = 0;
    }
    Script_AnimStepLoop();
}
