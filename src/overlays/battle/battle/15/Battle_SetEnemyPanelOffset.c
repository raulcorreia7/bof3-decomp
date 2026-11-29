#include "battle_15.h"

/* func_800AD0A8 */
MATCH void Battle_SetEnemyPanelOffset(s32 enemy_slot, s32 enemy_id) {
    switch (SELF(PartyMember)->facing) {
        case 0:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x = MEM_PTR(u8, 0x800E40BDu)[(enemy_id & HALF_MASK) * 0x88];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y = MEM_PTR(u8, 0x800E40BFu)[(enemy_id & HALF_MASK) * 0x88];
            break;
        case 1:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x = -MEM_PTR(u8, 0x800E40BDu)[(enemy_id & HALF_MASK) * 0x88];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y = MEM_PTR(u8, 0x800E40BFu)[(enemy_id & HALF_MASK) * 0x88];
            break;
        case 2:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x = -MEM_PTR(u8, 0x800E40BCu)[(enemy_id & HALF_MASK) * 0x88];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y = MEM_PTR(u8, 0x800E40BEu)[(enemy_id & HALF_MASK) * 0x88];
            break;
        case 3:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x = MEM_PTR(u8, 0x800E40BCu)[(enemy_id & HALF_MASK) * 0x88];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y = MEM_PTR(u8, 0x800E40BEu)[(enemy_id & HALF_MASK) * 0x88];
            break;
    }
}
