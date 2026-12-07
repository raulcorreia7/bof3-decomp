/* Stream in the party resources, rebuild the battlers, add Momo and Peco to the party and restage the party palettes. */
/* func_801FCF88 (scena12), func_801FAD1C (scena11), func_801FDE80 (scena09) */
#define SCENE_JOIN_MOMO_AND_PECO()                                            \
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_PECO, CHAR_ID_MOMO, 0U); \
    Party_BattlersBuild(PARTY_ORDER_FIELD);                                   \
    Party_MemberJoin(CHAR_ID_MOMO);                                           \
    Party_MemberJoin(CHAR_ID_PECO);                                           \
    Party_LoadPalettes()

/* func_801FAD1C (scena11), func_801FCF88 (scena12), func_801FDE80 (scena09) */
MATCH void Scene_JoinMomoPeco(void) {
    SCENE_JOIN_MOMO_AND_PECO();
}

/* Stream in the party resources, rebuild the battlers, add Peco to the party and restage the party palettes. */
/* func_801FDECC (scena09), func_801FAD68 (scena11), func_801FCFD4 (scena12) */
MATCH void Scene_JoinPeco(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_PECO, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_PECO);
    Party_LoadPalettes();
}
