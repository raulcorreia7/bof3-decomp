/* Remove Rei from the party and restage the party palettes. */
/* func_801FE244 (scena01), func_801FE198 (scena02), func_801FE12C (scena09), func_801FADF8 (scena11), func_801FD0B0
   (scena12) */
MATCH static void Scene_RemoveRei(void) {
    Party_MemberRemove(CHAR_ID_REI);
    Party_LoadPalettes();
}
