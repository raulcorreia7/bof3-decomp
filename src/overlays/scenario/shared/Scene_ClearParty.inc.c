/* Clear the party state's party order, battle order and party count, set the menu flags' low three bits, then run the effect callback. */
/* func_801F84AC (scena16), func_801FC8FC (scena00) */
MATCH static void Scene_ClearParty(void) {
    u8 flags;

    EMI_PartyLoadArchives(CHAR_ID_WHELP, CHAR_ID_BLANK, CHAR_ID_BLANK, EMI_FAMILY_PL);
    flags                 = PARTY_MENU_FLAGS();
    PARTY_FIELD_ORDER(0)  = 0xFFu;
    PARTY_FIELD_ORDER(1)  = 0xFFu;
    PARTY_FIELD_ORDER(2)  = 0xFFu;
    PARTY_BATTLE_ORDER(0) = 0xFFu;
    PARTY_BATTLE_ORDER(1) = 0xFFu;
    PARTY_BATTLE_ORDER(2) = 0xFFu;
    g_Game.party_size     = 0u;
    /* FAKE: statement boundary keeps a0=10 in the jal delay slot. */
    do {
        PARTY_MENU_FLAGS() = (u8)(flags | 7u);
    } while (0);
    Party_MemberJoin(CHAR_ID_WHELP);
}
