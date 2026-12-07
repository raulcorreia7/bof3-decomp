/* Adds Momo to the party with Garr. */
/* func_801FAC94 (scena11), func_801FCF00 (scena12) */
MATCH void Scene_JoinMomoWithGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}
