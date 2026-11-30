/* Remove Nina from the party and restage the party palettes. */
/* func_801FCEFC (scena03), func_801FD508 (scena05) */
MATCH static void Scene_RemoveNina(void) {
    Party_MemberRemove(CHAR_ID_NINA_YOUNG);
    Party_LoadPalettes();
}
