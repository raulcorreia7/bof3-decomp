/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_ShowPartyMessage2(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(2, i, j);
}
