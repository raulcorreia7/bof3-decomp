#include "battle_03.h"

/* func_801DAAE4 */
MATCH void Battle_BuildTurnOrder(void) {
    BattleRank temp;
    u16        total;
    u16        maximum;
    u16        agility;
    u8         index;
    u8         count;
    u8         rank;
    u8         enemy_rank;
    s32        mode;
    u8*        ability_mode;

    total   = 0;
    maximum = 0;
    for (count = 0; count < 3; count++) {
        if (D_801463BA == 0 || (g_Game.members[count].u.turn.action_flags.volatile_value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(count)) {
                agility = g_Game.members[count].chr.stats.agility;
                total += agility;
                if (maximum < agility) {
                    maximum = agility;
                }
            }
        }
    }

    for (count = (u8)total >> 8, index = 0; index < 3; index++) {
        if (D_801463BA == 0 || (g_Game.members[index].u.turn.action_flags.volatile_value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(index)) {
                D_801EB550[count].index = index;
                D_801EB550[count].value = 0;
                if (g_Game.members[index].u.turn.command.type == BATTLE_COMMAND_ABILITY) {
                    ability_mode = (u8*)&g_Abilities[g_Game.members[index].u.turn.command.id].type;
                    mode         = *ability_mode;
                    switch (mode) {
                        case 0:
                            D_801EB550[count].value = 4;
                            break;
                        case 1:
                        case 3:
                            D_801EB550[count].value = 2;
                            break;
                    }
                }
                if (g_Game.members[index].u.turn.command.type == BATTLE_COMMAND_ITEM) {
                    D_801EB550[count].value = 1;
                }
                rank                    = func_801DB434(g_Game.members[index].chr.level, 1);
                D_801EB550[count].value = (s16)(D_801EB550[count].value * g_BattleTurnPriorityMultipliers[rank]) / 100;
                D_801EB550[count].value += g_Game.members[index].chr.stats.agility;
                count++;
            }
        }
    }

    for (index = 3; index < 11; index++) {
        if (D_801463BA == 0 || (g_BattleEnemyBattlers[index - 3].turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(index)) {
                enemy_rank              = func_801DB434(g_BattleEnemyBattlers[index - 3].level, 0);
                D_801EB550[count].value = g_BattleEnemyBattlers[index - 3].stats.agility + D_801EAF48[enemy_rank][RANDOM_MASK(0xF)];
                D_801EB550[count].index = index;
                count++;
            }
        }
    }

    g_Battle.turn_count = count;
    if (count >= 2) {
        for (index = 0; index < g_Battle.turn_count - 1; index++) {
            for (count = index + 1; count < g_Battle.turn_count; count++) {
                if (D_801EB550[index].value < D_801EB550[count].value) {
                    temp              = D_801EB550[index];
                    D_801EB550[index] = D_801EB550[count];
                    D_801EB550[count] = temp;
                }
            }
        }
    }

    for (count = 0; count < 11; count++) {
        g_Battle.turn_order[count] = 0xFF;
    }
    for (count = 0; count < g_Battle.turn_count; count++) {
        g_Battle.turn_order[count] = D_801EB550[count].index;
    }
    g_Battle.turn_cursor = 0;
}
