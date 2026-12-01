/* Adds Momo to the party with Garr. */
MATCH static void Scene_JoinMomoWithGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}
