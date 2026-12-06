/* Shared by 19 units; verify every image after a change. */
MATCH static void PlChar_UpdateCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
