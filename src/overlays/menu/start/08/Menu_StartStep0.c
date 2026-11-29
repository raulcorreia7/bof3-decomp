#include "start_08.h"

/* func_801D177C */
MATCH void Menu_StartStep0(void) {
    s8         i;
    s8         j;
    Character* chr;

    D_80148655 = 0;
    D_80148662 = 0;
    D_80148663 = 0;
    D_80148664 = 0;
    D_8014866A = 0;
    D_80148669 = 0;
    D_80148668 = 0;
    D_80148665 = 0;
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        ((s8*)&D_80148668)[i] = 0;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        Char_RebuildStats(&g_Characters[g_CharSlot[g_PartyFieldOrder[i]]]);
    }
    i = 0;
    while (i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK)) {
        s_PartyCharacterIds[i] = g_PartyFieldOrder[i];
        D_801ED613[i]          = g_PartyBattleOrder[i];
        i++;
    }
    for (; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        s_PartyCharacterIds[i] = 0xFF;
        D_801ED613[i]          = 0xFF;
    }
    D_80148661 = 0;
    i          = 0;
    chr        = g_Characters;
    for (; i < 8; i++) {
        if (chr->hp < (chr->stats.max_hp >> 2)) {
            chr->status |= STATUS_LOW_HP;
        } else {
            chr->status &= ~STATUS_LOW_HP;
        }
        chr++;
    }
    for (i = 0; i < 5; i++) {
        s_ChoiceMenuCursors[i] = 0;
        s_ChoiceMenuValues[i]  = 0;
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        u8* row;

        j   = 0;
        row = s_SkillOrderCursors[i];
        for (; j < 4; j++) {
            row[j] = 0;
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        u8* row0;
        u8* row1;

        j    = 0;
        row0 = s_SkillOrderTypes[i];
        row1 = s_SkillOrderGroups[i];
        for (; j < 6; j++) {
            row0[j] = 0;
            row1[j] = 0;
        }
    }
    D_801ED891 = 0;
    D_801ED890 = 0;
    if (D_80148660 == 1) {
        g_MenuStep.step     = 5;
        g_MenuStep.sub_step = 5;
    } else {
        func_801D1FDC();
        g_MenuStep.sub_step = 0;
        g_MenuStep.step++;
    }
}
