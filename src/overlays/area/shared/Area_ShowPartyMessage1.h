/* Shared by 4 units; verify every image after a change. */
MATCH static void Area_ShowPartyMessage1(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(1, i, j);
}
