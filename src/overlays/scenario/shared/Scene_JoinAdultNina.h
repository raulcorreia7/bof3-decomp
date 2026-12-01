/* Stream in the party resources, rebuild the battlers, add adult Nina to the party and restage the party palettes. */
/* func_801FDE0C (scena09), func_801FABC0 (scena11), func_801FCE2C (scena12) */
MATCH static void Scene_JoinAdultNina(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}
