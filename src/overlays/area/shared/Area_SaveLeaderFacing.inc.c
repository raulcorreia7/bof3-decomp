/* Shared by 3 units; verify every image after a change. */
MATCH static void Area_SaveLeaderFacing(void) {
    g_ScriptVars[1] = g_Game.members[0].facing;
}
