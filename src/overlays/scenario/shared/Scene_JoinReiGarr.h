/* Stream in the party resources, rebuild the battlers, add Rei and Garr to the party and restage the party palettes. */
/* func_801FADAC (scena11), func_801FD018 (scena12) */
MATCH static void Scene_JoinReiGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_LoadPalettes();
}
