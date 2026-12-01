/* Shared by 7 units; verify every image after a change. */
MATCH static void UI_MessageShowParty(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(0, i, j);
}
