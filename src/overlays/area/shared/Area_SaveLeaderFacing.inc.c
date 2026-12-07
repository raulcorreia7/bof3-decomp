/* Shared by 3 units; verify every image after a change. */
/* func_801F2DBC (area133), func_801F2EB8 (area131), func_801F3218 (area094) */
MATCH void Area_SaveLeaderFacing(void) {
    g_ScriptVars[1] = g_Game.members[0].facing;
}
