/* Remove Garr from the party and restage the party palettes. */
/* func_801FE2E4 (scena06), func_801FE184 (scena09), func_801FAE20 (scena11), func_801FD0D8 (scena12) */
MATCH static void Scene_RemoveGarr(void) {
    Party_MemberRemove(CHAR_ID_GARR);
    Party_LoadPalettes();
}
