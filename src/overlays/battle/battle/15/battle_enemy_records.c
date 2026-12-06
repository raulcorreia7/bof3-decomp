/* The fields of an enemy record and the merge of enemy panels. */
#include "battle_15.h"

/* func_8009CF80 */
MATCH void Battle_SetEnemyResistance(u8* record, s32 index, s32 new_value) {
    switch (index & BYTE_MASK) {
        case 0:
            record[0xCF] = new_value;
            break;
        case 1:
            record[0xD0] = new_value;
            break;
        case 2:
            record[0xD1] = new_value;
            break;
        case 3:
            record[0xD2] = new_value;
            break;
        case 4:
            record[0xD3] = new_value;
            break;
        case 5:
            record[0xD4] = new_value;
            break;
        case 6:
            record[0xD5] = new_value;
            break;
        case 7:
            record[0xD7] = new_value;
            break;
    }
}

/* func_8009CFEC */
MATCH void Battle_MergeEnemyPanels(void) {
    PanelOwner entries[8];
    u8         count;
    u8         i;
    u8         j;
    u8         found;

    count = 0;
    found = 0;
    for (i = 0; i < D_801EB5A8; i++) {
        for (j = 0; j < count; j++) {
            if (g_BattleEnemyBattlers[D_801ED9B0[i].owner_index].enemy_id.byte.type != g_BattleEnemyBattlers[entries[j].owner_index].enemy_id.byte.type) {
                continue;
            }
            if (D_801ED9B0[i].panel_id != entries[j].panel_id) {
                continue;
            }
            found = 1;
            break;
        }
        if (!found) {
            entries[count] = D_801ED9B0[i];
            count++;
        }
        found = 0;
    }
    D_801EB5A8 = count;
    for (i = 0; i < D_801EB5A8; i++) {
        D_801ED9B0[i] = entries[i];
    }
}

static u8 s_gap_80096950[4] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
