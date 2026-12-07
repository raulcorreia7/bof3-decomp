/* Requests the menu and clears the actor state when the menu pad mask is
 * pressed and the run lock is off, playing the menu cue; reports whether it
 * fired.
 */
/* func_801F5034 (area104), func_801F5578 (area121) */
MATCH static bool Area_GameRequestMenuOnInput(void) {
    if ((g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) == 0) {
        return 0;
    }
    if (g_Game.flags & GAME_FLAG_MENU_LOCK) {
        return 0;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
    g_GameStateIndex = GAME_REQUEST_MENU;
    ACTOR_CLEAR_STEP();
    return 1;
}
