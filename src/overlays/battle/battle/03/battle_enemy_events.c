#include "battle_03.h"
#include "hooks/gameplay.h"
#include "hooks/mods.h"
#include "platform/seams.h"

/* The enemy sounds, drops, defeat, critical hits and the desert defeat. */

/* func_801E52F0 */
MATCH void Battle_PlayEnemySE(u16 se_id) {
    u16 masked_id;

    masked_id = se_id & HALF_MASK;
    if (masked_id != 0xFFFFu) {
        SND_SEPlay(masked_id);
    }
}

/* func_801E531C */
MATCH static void Battle_RollEnemyDrops(void) {
    DropChances chances = g_BattleDropChances;
    u8          i;
    u8          j;

    HOOK_FUNC_VOID(HOOK_FUNC_BATTLE_ROLL_DROPS);
    Seam_ClampU8(&g_Battle.outcome.drop_count, BATTLE_DROP_COUNT_MAX);
    for (i = 0; i < ARRAY_COUNT(g_BattleCurrentEnemy->drops); i++) {
        if (!g_BattleCurrentEnemy->drops[i].item || !g_BattleCurrentEnemy->drops[i].rate) {
            continue;
        }
        if (HOOK_VALUE(HOOK_DROP_CHANCE,
                       SEAM_EXPR(chances.chance[g_BattleCurrentEnemy->drops[i].rate],
                                 ReadU8(chances.chance, BATTLE_DROP_RATE_COUNT,
                                        g_BattleCurrentEnemy->drops[i].rate, 0)),
                       g_BattleCurrentEnemy->type, i) < RANDOM_MASK(BYTE_MASK)) {
            continue;
        }
        Seam_ClampU8(&g_Battle.outcome.drop_count, BATTLE_DROP_COUNT_MAX);
        for (j = 0; j < g_Battle.outcome.drop_count; j++) {
            if (g_Battle.outcome.drops.items[j] == g_BattleCurrentEnemy->drops[i].item) {
                g_Battle.outcome.drops.item_counts[j]++;
                g_BattleCurrentEnemy->drops[i].item = 0;
                /* A break and count check change the branch at +0xB0. */
                goto next;
            }
        }
        g_Battle.outcome.drops.items[g_Battle.outcome.drop_count]       = g_BattleCurrentEnemy->drops[i].item;
        g_Battle.outcome.drops.item_counts[g_Battle.outcome.drop_count] = 1;
        if (g_Battle.outcome.drop_count < BATTLE_DROP_COUNT_MAX) {
            g_Battle.outcome.drop_count++;
        }
        g_BattleCurrentEnemy->drops[i].item = 0;
    next:;
    }
}

/* func_801E54EC */
MATCH void Battle_DefeatEnemy(void) {
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_HIDDEN;
    (void)HOOK_EVENT(HOOK_ENEMY_DEFEATED, SELF(PartyMember)->slot);
    g_Battle.outcome.reward_exp += g_BattleCurrentEnemy->exp;
    g_Battle.outcome.reward_zenny += g_BattleCurrentEnemy->zenny;
    g_BattleCurrentEnemy->status |= STATUS_KO;
    g_BattleCurrentEnemy->zenny = 0;
    Battle_CancelTurn(SELF(PartyMember)->slot);
    Battle_RollEnemyDrops();
    if (--g_Battle.living_enemy_count == 0) {
        g_Battle.outcome.result |= BATTLE_RESULT_VICTORY;
    }
    if (((g_Battle.flags & BATTLE_STATE_INFLUENCE) != 0) && (g_Battle.influence_battler == SELF(PartyMember)->slot)) {
        g_Battle.flags &= ~BATTLE_STATE_INFLUENCE;
    }
    Battle_SetEnemyDefeated(g_BattleCurrentEnemy->enemy_id.byte.type);
    GFX_PaletteFreeFadeTarget(SELF(void));
    g_BattleCurrentEnemy->turn.damage_flags.value &=
        ~(BATTLER_DAMAGE_REACT_ANIM | BATTLER_DAMAGE_REACT_BLOCKED | BATTLER_DAMAGE_TAKEN);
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
        EnemyBattler* enemy = g_BattleCurrentEnemy;
        enemy->turn.damage_flags.value &= ~BATTLER_DAMAGE_ROW_PRESENT;
        if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) == 0u) {
            enemy->turn.command.type = BATTLE_COMMAND_EXAMINE;
        }
    }
}

/* func_801E5704 */
MATCH void Battle_TriggerCritical(void) {
    ENEMY_TRIGGER_CRITICAL(g_BattleCurrentEnemy);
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

/* Merged from battle_effects.c */
/* The effect slots and the battler, magic and boss effect runners. */

/* Dispatches each active queued slot through its selected handler.
 */
/* func_801E5824 */
MATCH void Battle_UpdateEffects(void) {
    ModeHandlers4 handlers;
    Callback*     funcs;
    BattleEffect* effect;
    PartyMember*  target;
    s32           i;

    handlers = g_BattleEffectModeHandlers;
    i        = 0;
    funcs    = handlers.modes;
    effect   = g_BattleEffects;
    do {
        if (g_BattleEffects[i].header.flags != 0u) {
            target               = g_BattleEffects[i].target.party;
            g_BattleActiveEffect = effect;
            SELF_SET(effect);
            g_BattleEffectBattler = target;
            funcs[effect->slot_mode]();
        }
        effect++;
        i += 1;
    } while (i < BATTLE_EFFECT_COUNT);
}

/* Queued-slot entries (stride 0x78). */

/* func_801E590C */
MATCH u32 Battle_AllocEffect(BattleEffectMode mode, u32 effect_type) {
    u8 index;

    for (index = 0u; index < BATTLE_EFFECT_COUNT; index++) {
        if ((g_BattleEffects[index].header.flags & 0x1u) == 0u) {
            g_BattleEffects[index].header.flags |= 1u;
            g_BattleEffects[index].slot_mode   = mode;
            g_BattleEffects[index].effect_type = effect_type;
            return index;
        }
    }
    Seam_ReclaimBattleEffectSlot(g_BattleEffects, BATTLE_EFFECT_COUNT, BATTLE_EFFECT_MODE_BATTLER, mode, effect_type);
    return 0xFFu;
}

/* func_801E5988 */
MATCH void Effect_Reset(void) {
    g_BattleActiveEffect->header.flags = 0u;
    g_BattleActiveEffect->effect_type  = 0u;
    g_BattleActiveEffect->slot_mode    = 0u;
    g_BattleActiveEffect->header.mode  = 0u;
    g_BattleActiveEffect->header.step  = 0u;
    g_BattleActiveEffect->sub.vars     = 0u;
    g_BattleActiveEffect->pick.vars    = 0u;
    g_BattleActiveEffect->scale_flag   = 0u;
    g_BattleActiveEffect->tint.rgb.r   = 0u;
    g_BattleActiveEffect->tint.rgb.g   = 0u;
    g_BattleActiveEffect->tint.rgb.b   = 0u;
}

/* Queued-slot entries (stride 0x78) whose key-state bytes are cleared. */

/* func_801E5A38 */
MATCH void Battle_ClearEffectSlots(void) {
    u8 index;

    index = 0u;
    do {
        u32 n;

        n = index;
        index += 1u;
        g_BattleEffects[n].header.flags = 0u;
        g_BattleEffects[n].effect_type  = 0u;
        g_BattleEffects[n].slot_mode    = 0u;
        g_BattleEffects[n].header.mode  = 0u;
        g_BattleEffects[n].header.step  = 0u;
        g_BattleEffects[n].sub.vars     = 0u;
        g_BattleEffects[n].pick.vars    = 0u;
        g_BattleEffects[n].scale_flag   = 0u;
        g_BattleEffects[n].tint.rgb.r   = 0u;
        g_BattleEffects[n].tint.rgb.g   = 0u;
        g_BattleEffects[n].tint.rgb.b   = 0u;
    } while (index < BATTLE_EFFECT_COUNT);
}

/* func_801E5AEC */
MATCH void Battle_EffectIdle(void) {
}

/* func_801E5AF4 */
MATCH void Battle_RunBattlerEffect(void) {
    BattleBattlerEffectStepHandlers table = g_BattleBattlerEffectStepHandlers;

    table.steps[g_BattleActiveEffect->effect_type]();
}

/* func_801E5B8C */
MATCH void Battle_RunMagicEffect(void) {
    BattleMagicEffectStepHandlers table;

    table = g_BattleMagicEffectStepHandlers;
    table.steps[g_BattleActiveEffect->effect_type]();
}

/* func_801E5C1C */
MATCH void Battle_RunBossEffect(void) {
    StepHandlers8 handlers;

    handlers = g_BattleBossEffectStepHandlers;
    handlers.steps[g_BattleActiveEffect->effect_type]();
}
