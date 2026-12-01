/* Stream in the party resources, rebuild the battlers, add Peco to the party and restage the party palettes. */
/* func_801FDECC (scena09), func_801FAD68 (scena11), func_801FCFD4 (scena12) */
MATCH static void Scene_JoinPeco(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_PECO, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_PECO);
    Party_LoadPalettes();
}
