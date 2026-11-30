/* Frees the palette slot of the running actor when the area changes, else rewinds the script cursor by 2. */
/* func_801F35A4 (area198), func_801F3CE4 (area174) */
MATCH static void Area_PaletteFreeOnChange(void) {
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        GFX_PaletteFreeSlotOwner(g_Self);
    } else {
        g_ScriptState->cursor = (g_ScriptState->cursor - 2u);
    }
}
