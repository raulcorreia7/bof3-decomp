/* The status fade effects. */
#include "battle_03.h"

/* func_801DDAB4 */
MATCH void Battle_StartStatusFade(u32 status) {
    if ((status & 0x80u) != 0u) {
        GFX_PaletteAllocFade(SELF(void), -6, -10, 0, 0);
    }
}

/* func_801DDAF0 */
MATCH static void Battle_SpawnPartyEffect(void) {
    PartyMember*          work_a;
    volatile PartyMember* work_b;
    u32                   index;

    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 6u) & BYTE_MASK;
    work_a                              = SELF(PartyMember);
    g_BattleEffects[index].arg.count    = 0u;
    work_b                              = SELF(PartyMember);
    g_BattleEffects[index].target.party = work_a;
    g_BattleEffects[index].pos.x        = work_b->pos.x;
    g_BattleEffects[index].pos.y        = work_b->pos.y;
    g_BattleEffects[index].pos.z.fixed  = work_b->pos.z.fixed;
}

/* Active-enemy flag bytes: element 0 of this stride-0x118 table corresponds to
 * master record slot 3 (the three preceding slots are the party members). */

/* func_801DDB7C */
MATCH void Battle_SpawnActorEffects(void) {
    PartyMember*  work;
    EnemyBattler* enemy;
    u8            index;

    index = 0u;
    while (index < 3u) {
        if (ACTOR_IN_USE(g_Game.members[index])) {
            work = &g_Game.members[index];
            SELF_SET((work));
            g_GameState = work;
            Battle_SpawnPartyEffect();
        } else {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0u);
        }
        index += 1u;
    }

    index = 3u;
    while (index < 11u) {
        if ((ENEMY_COMBATANT(index).header.flags & 0x1u) != 0u) {
            enemy = (EnemyBattler*)g_BattleEnemies + index;
            SELF_SET((enemy));
            BATTLE_CURRENT_ENEMY_PTR = enemy;
            Battle_SpawnPartyEffect();
        } else {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0u);
        }
        index += 1u;
    }
}

/* Countdown/retry state bytes: per-battler fields viewed as arrays whose
 * element stride equals one battler record (0x140 local, 0x118 enemy).
 * D_801EAFFC holds short-counter thresholds; D_801EAFF4 maps a retry-state
 * byte to the retry percentage used for the long-shot reroll below. */

/* func_801DDCB4 */
MATCH u8 Battle_RollStatusRecovery(u32 battler_index) {
    u32 id;
    u32 id2;
    u8  counter;
    u8  state;
    s32 limit;
    s32 r100;
    u8* rt;
    /* FAKE: retail keeps the enemy row index in v0 and scales it in v1. */
    FAKE_REG(u32, enemy_index, "v0");

    id = battler_index & BYTE_MASK;
    if (id < 3u) {
        counter = g_Game.members[id].u.turn.counter & BYTE_MASK;
    } else {
        counter = ENEMY_COMBATANT(id).turn.counter & BYTE_MASK;
    }
    if (counter == 0u) {
        return 0u;
    }

    r100 = RANDOM_PERCENT();
    if (counter < 3u ? (s_BattleStatusRecoveryChances[counter] >= r100) : (r100 < 76)) {
        return 1u;
    }

    rt  = s_BattleStatusRecoveryPenalties;
    id2 = battler_index & BYTE_MASK;
    if (id2 < 3u) {
        state = g_Game.members[id2].chr.stats.resistances[RES_INDEX_STATUS];
    } else {
        enemy_index = id2 - 3u;
        state       = g_BattleEnemyBattlers[enemy_index].stats.resistances[RES_INDEX_STATUS];
    }

    limit = 10000 - rt[state] * 50;
    return (RANDOM_MOD(10000) <= limit) ? 1u : 0u;
}
