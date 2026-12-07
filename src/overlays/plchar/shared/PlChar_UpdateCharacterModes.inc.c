/* Shared by 19 units; verify every image after a change. */
MATCH static void PlChar_UpdateCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* Shared by 19 units; verify every image after a change. */
MATCH static void PlChar_UpdateCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
