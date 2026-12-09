/* The enemy sounds, drops, defeat, critical hits and the desert defeat. */
#include "battle_03.h"

/* func_801E52F0 */
MATCH void Battle_PlayEnemySE(u16 se_id) {
    u16 masked_id;

    masked_id = se_id & HALF_MASK;
    if (masked_id != 0xFFFFu) {
        SND_SEPlay(masked_id);
    }
}

/* rolls the current enemy's two drop rows: a row with an item and rate passes when its g_BattleDropChances chance is
 * at least RANDOM_MASK(0xFF); a passing item bumps its drop count or is appended with count 1 (at most 15 entries),
 * and the row's item is cleared.
 */
/* func_801E531C */
MATCH static void Battle_RollEnemyDrops(void) {
    DropChances chances;
    u8          i;
    u8          j;

    chances = g_BattleDropChances;
    for (i = 0; i < ARRAY_COUNT(g_BattleCurrentEnemy->drops); i++) {
        if (g_BattleCurrentEnemy->drops[i].item != 0 && g_BattleCurrentEnemy->drops[i].rate != 0) {
            if (chances.chance[g_BattleCurrentEnemy->drops[i].rate] >= (RANDOM_MASK(BYTE_MASK))) {
                for (j = 0; j < g_Battle.outcome.drop_count; j++) {
                    if (g_Battle.outcome.drops.items[j] == g_BattleCurrentEnemy->drops[i].item) {
                        g_Battle.outcome.drops.item_counts[j]++;
                        g_BattleCurrentEnemy->drops[i].item = 0;
                        goto next; /* the item is already listed */
                    }
                }
                g_Battle.outcome.drops.items[g_Battle.outcome.drop_count]       = g_BattleCurrentEnemy->drops[i].item;
                g_Battle.outcome.drops.item_counts[g_Battle.outcome.drop_count] = 1;
                if (g_Battle.outcome.drop_count < BATTLE_DROP_COUNT_MAX) {
                    g_Battle.outcome.drop_count++;
                }
                g_BattleCurrentEnemy->drops[i].item = 0;
            }
        }
    next:;
    }
}

/* func_801E54EC */
MATCH void Battle_DefeatEnemy(void) {
    u8            count;
    s32           saved_value;
    volatile u32* acc;

    SELF(PartyMember)->header.flags = SELF(PartyMember)->header.flags | ACTOR_FLAG_HIDDEN;
    acc                             = &g_Battle.outcome.reward_exp;
    *acc += g_BattleCurrentEnemy->exp;
    g_Battle.outcome.reward_zenny += g_BattleCurrentEnemy->zenny;
    g_BattleCurrentEnemy->status |= STATUS_KO;
    g_BattleCurrentEnemy->zenny = 0;
    Battle_CancelTurn(SELF(PartyMember)->slot);
    Battle_RollEnemyDrops();
    count                       = g_Battle.living_enemy_count - 1;
    g_Battle.living_enemy_count = count;
    saved_value                 = count == 0;
    if (saved_value) {
        g_Battle.outcome.result |= BATTLE_RESULT_VICTORY;
    }
    if (((g_Battle.flags & BATTLE_STATE_INFLUENCE) != 0) && (g_Battle.influence_battler == SELF(PartyMember)->slot)) {
        g_Battle.flags &= ~BATTLE_STATE_INFLUENCE;
    }
    Battle_SetEnemyDefeated(g_BattleCurrentEnemy->enemy_id.byte.type);
    GFX_PaletteFreeFadeTarget(SELF(void));
    g_BattleCurrentEnemy->turn.damage_flags.value &=
        ~(BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN);
    Battle_ClearSlotPending(SELF(PartyMember)->slot);
    SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_STANCE;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E567C */
MATCH void Battle_ResetEnemyTurn(void) {
    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
    SELF(PartyMember)->header.step = 0u;
    Battle_ClearSlotPending(SELF(PartyMember)->slot);

    {
        volatile EnemyBattler* enemy = BATTLE_CURRENT_ENEMY_PTR;
        enemy->turn.damage_flags.volatile_value &= 0xFFFFFDFFu;
        if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) == 0u) {
            enemy->turn.command.type = BATTLE_COMMAND_EXAMINE;
        }
    }
}

/* func_801E5704 */
MATCH void Battle_TriggerCritical(void) {
    volatile u16* gate;
    u16           half;
    if (((BATTLE_CURRENT_ENEMY_PTR->event_flags & ENEMY_EVENT_CRITICAL) != 0u) && (RANDOM_MASK(1u) != 0u)) {
        gate        = &g_Battle.flags;
        half        = (*gate | BATTLE_STATE_CRITICAL);
        *(u16*)gate = half;
        Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2u);
    }
}

/* func_801E5768 */
MATCH void Battle_RunDesertDefeat(void) {
    if (((g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) != 0u) &&
        (g_GameArea.last_area_id == AREA_ID_DESERT_OF_DEATH_MAP)) {
        g_ScenarioState.step     = 1u;
        g_ScenarioState.sub_step = 0x19u;
        Game_SetScriptActive();
        Battle_EndToArea();
    }
}

/* func_801E57C8 */
MATCH void Battle_EndDesertDefeat(void) {
    if (((g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) != 0u) &&
        (g_GameArea.last_area_id == AREA_ID_DESERT_OF_DEATH_MAP)) {
        UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
        g_Battle.phase.sub_step = (g_Battle.phase.sub_step + 1u);
    }
}
