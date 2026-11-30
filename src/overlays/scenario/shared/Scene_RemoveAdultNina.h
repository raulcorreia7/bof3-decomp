/* Remove adult Nina from the party and restage the party palettes. */
/* func_801FE20C (scena09), func_801FAE98 (scena11), func_801FD150 (scena12) */
MATCH static void Scene_RemoveAdultNina(void) {
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}
