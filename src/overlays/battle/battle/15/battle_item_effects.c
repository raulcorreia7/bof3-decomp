#include "battle_15.h"
#include "platform/seams.h"

/* The queued hit and the recovery effects: heal, cure, drain, revive and the status inflictions. */
#include "hooks/mods.h"

/* Applies the queued hit's HP and AP changes to the target and runs the hit's effect handler. */
/* func_8009D198 */
MATCH void Battle_ApplyQueuedHit(void) {
    u8  effect;
    u16 action_word;

    if (BATTLER_IS_PLAYER(g_Battle.target)) {
        g_Game.members[g_Battle.target].u.turn.target_flags |=
            BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED | BATTLE_HIT_AP_LANDED;
    } else {
        ENEMY_COMBATANT(g_Battle.target).turn.target_flags |=
            BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED | BATTLE_HIT_AP_LANDED;
    }

    if (g_Battle.action_type != BATTLE_ACTION_ABILITY || g_Battle.action_id != ABILITY_MEDITATION) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            if (g_Game.members[g_Battle.active_battler].u.turn.action_flags.value & BATTLER_ACTION_MEDITATION) {
                {
                    volatile u16* p = &g_BattleCalcStats[1].intelligence;
                    *p              = *p * (g_Game.members[g_Battle.active_battler].meditation_counter + 1);
                }
                g_Game.members[g_Battle.active_battler].meditation_counter = 0;
                g_Game.members[g_Battle.active_battler].u.turn.action_flags.value &= ~BATTLER_ACTION_MEDITATION;
            }
        } else if (ENEMY_COMBATANT(g_Battle.active_battler).turn.action_flags.value & BATTLER_ACTION_MEDITATION) {
            {
                volatile u16* p = &g_BattleCalcStats[1].intelligence;
                *p              = *p * (ENEMY_COMBATANT(g_Battle.active_battler).meditation_counter + 1);
            }
            ENEMY_COMBATANT(g_Battle.active_battler).meditation_counter = 0;
            ENEMY_COMBATANT(g_Battle.active_battler).turn.action_flags.value &= ~BATTLER_ACTION_MEDITATION;
        }
    }

    if (g_Battle.action_type == BATTLE_ACTION_ABILITY) {
        effect = g_BattleAbilityEffectIds[(u16)g_Battle.action_id];
        (void)HOOK_EVENT(HOOK_ABILITY_USE, g_Battle.active_battler, g_Battle.target, g_Battle.action_id);
    } else {
        action_word = g_Battle.action->ability_id;
        effect      = g_BattleCategoryEffectIds[action_word >> 8][(u8)action_word];
        (void)HOOK_EVENT(HOOK_ITEM_USE, g_Battle.active_battler, g_Battle.target, action_word >> 8,
                         action_word & BYTE_MASK);
    }
    if (!HOOK_EVENT(HOOK_ABILITY_EFFECT, effect, g_Battle.action_type, g_Battle.action_id)) {
        SYS_DISPATCH_CHECKED(g_BattleItemEffects, BATTLE_ITEM_EFFECT_COUNT, effect);
    }

    if (BATTLER_IS_PLAYER(g_Battle.target)) {
        if (g_Game.members[g_Battle.target].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            g_Battle.target_record->hp_change = 0;
            g_Battle.target_record->ap_change = 0;
        }
    } else if (ENEMY_COMBATANT(g_Battle.target).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
        g_Battle.target_record->hp_change = 0;
        g_Battle.target_record->ap_change = 0;
    }

    HOOK_UPDATE(HOOK_HIT_HP, g_Battle.target_record->hp_change, g_Battle.target);
    if (g_Battle.target_record->hp_change >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)) + 1) {
        g_Battle.target_record->hp_change = HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    }
    CLAMP_MIN(g_Battle.target_record->hp_change, -HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)));
    if (g_Battle.target_record->hp_change != 0) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Battle.target_record->hp_change > 0) {
                if (g_Battle.target_record->hp_change < g_Game.members[g_Battle.target].chr.hp) {
                    g_Game.members[g_Battle.target].chr.hp -= g_Battle.target_record->hp_change;
                } else {
                    if (g_Battle.target_record->hp_change - g_Game.members[g_Battle.target].chr.hp <
                        g_Game.members[g_Battle.target].chr.willpower) {
                        if (!(g_Game.members[g_Battle.target].u.turn.action_flags.value &
                              BATTLER_ACTION_DRAGON_FORM_QUEUED) &&
                            !(g_Game.members[g_Battle.target].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                            g_Game.members[g_Battle.target].u.turn.damage_flags.value |=
                                BATTLER_DAMAGE_WILLPOWER_SURVIVED;
                        }
                    }
                    g_Game.members[g_Battle.target].chr.hp = 0;
                }
            } else if (g_Game.members[g_Battle.target].chr.hp - g_Battle.target_record->hp_change <
                       g_Game.members[g_Battle.target].chr.stats.max_hp) {
                g_Game.members[g_Battle.target].chr.hp -= g_Battle.target_record->hp_change;
            } else {
                g_Game.members[g_Battle.target].chr.hp = g_Game.members[g_Battle.target].chr.stats.max_hp;
                g_Game.members[g_Battle.target].u.turn.target_flags |= BATTLE_HIT_HP | BATTLE_HIT_HP_MAX;
                g_Game.members[g_Battle.target].u.turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).hp != 0xFFFF) {
            if (g_Battle.target_record->hp_change > 0) {
                if (g_Battle.target_record->hp_change < ENEMY_COMBATANT(g_Battle.target).hp) {
                    ENEMY_COMBATANT(g_Battle.target).hp -= g_Battle.target_record->hp_change;
                } else {
                    ENEMY_COMBATANT(g_Battle.target).hp = 0;
                }
            } else if (ENEMY_COMBATANT(g_Battle.target).hp - g_Battle.target_record->hp_change <
                       ENEMY_COMBATANT(g_Battle.target).stats.max_hp) {
                ENEMY_COMBATANT(g_Battle.target).hp -= g_Battle.target_record->hp_change;
            } else {
                ENEMY_COMBATANT(g_Battle.target).hp = ENEMY_COMBATANT(g_Battle.target).stats.max_hp;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags |= BATTLE_HIT_HP | BATTLE_HIT_HP_MAX;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            }
        }
    }

    HOOK_UPDATE(HOOK_HIT_AP, g_Battle.target_record->ap_change, g_Battle.target);
    if (g_Battle.target_record->ap_change >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)) + 1) {
        g_Battle.target_record->ap_change = HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    }
    CLAMP_MIN(g_Battle.target_record->ap_change, -HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)));
    if (g_Battle.target_record->ap_change != 0) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Battle.target_record->ap_change > 0) {
                if (g_Battle.target_record->ap_change < g_Game.members[g_Battle.target].chr.ap) {
                    g_Game.members[g_Battle.target].chr.ap -= g_Battle.target_record->ap_change;
                } else {
                    g_Game.members[g_Battle.target].chr.ap = 0;
                }
            } else if (g_Game.members[g_Battle.target].chr.ap - g_Battle.target_record->ap_change <
                       g_Game.members[g_Battle.target].chr.stats.max_ap) {
                g_Game.members[g_Battle.target].chr.ap -= g_Battle.target_record->ap_change;
            } else {
                g_Game.members[g_Battle.target].chr.ap = g_Game.members[g_Battle.target].chr.stats.max_ap;
                g_Game.members[g_Battle.target].u.turn.target_flags |= BATTLE_HIT_AP | BATTLE_HIT_AP_MAX;
                g_Game.members[g_Battle.target].u.turn.target_flags &= ~BATTLE_HIT_AP_LANDED;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).ap != 0xFFFF) {
            if (g_Battle.target_record->ap_change > 0) {
                if (g_Battle.target_record->ap_change < ENEMY_COMBATANT(g_Battle.target).ap) {
                    ENEMY_COMBATANT(g_Battle.target).ap -= g_Battle.target_record->ap_change;
                } else {
                    ENEMY_COMBATANT(g_Battle.target).ap = 0;
                }
            } else if (ENEMY_COMBATANT(g_Battle.target).ap - g_Battle.target_record->ap_change <
                       HOOK_SELECT(ENEMY_COMBATANT(g_Battle.target).stats.max_hp,
                                   HOOK_FIX(HOOK_FIX_ENEMY_AP_HEAL_CAP)
                                       ? ENEMY_COMBATANT(g_Battle.target).stats.max_ap
                                       : ENEMY_COMBATANT(g_Battle.target).stats.max_hp)) {
                /* Retail compares the AP overflow against max_hp, not max_ap. */
                ENEMY_COMBATANT(g_Battle.target).ap -= g_Battle.target_record->ap_change;
            } else {
                ENEMY_COMBATANT(g_Battle.target).ap = ENEMY_COMBATANT(g_Battle.target).stats.max_ap;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags |= BATTLE_HIT_AP | BATTLE_HIT_AP_MAX;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags &= ~BATTLE_HIT_AP_LANDED;
            }
        }
    }

    if (Seam_DeferDrainApply() && (g_Battle.action->drain_flags == 1 || g_Battle.action->drain_flags == 2)) {
        s16 drain_value = 0;
        s16 gained      = 0;

        if (g_Battle.action->drain_flags == 1) {
            if (BATTLER_IS_PLAYER(g_Battle.target) || ENEMY_COMBATANT(g_Battle.target).hp != HALF_MASK) {
                drain_value = g_Battle.target_record->hp_change > 0 ? g_Battle.target_record->hp_change : 0;
            }
            if (g_Battle.active_battler < 3) {
                if (g_Game.members[g_Battle.active_battler].chr.stats.max_hp <
                    g_Game.members[g_Battle.active_battler].chr.hp + drain_value) {
                    g_Battle.action->drain_flags |= BATTLE_DRAIN_FLAG_HP_OVERFLOW;
                }
                gained = Char_AddPoints(&g_Game.members[g_Battle.active_battler].chr.hp,
                                        g_Game.members[g_Battle.active_battler].chr.stats.max_hp, drain_value);
            } else {
                if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp <
                    ENEMY_COMBATANT(g_Battle.active_battler).hp + drain_value) {
                    g_Battle.action->drain_flags |= BATTLE_DRAIN_FLAG_HP_OVERFLOW;
                }
                gained = Char_AddPoints(&ENEMY_COMBATANT(g_Battle.active_battler).hp,
                                        ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp, drain_value);
            }
            Battle_QueueAction(-gained, g_BattleActiveBattler_nv);
        } else {
            if (BATTLER_IS_PLAYER(g_Battle.target) || ENEMY_COMBATANT(g_Battle.target).ap != HALF_MASK) {
                drain_value = g_Battle.target_record->ap_change > 0 ? g_Battle.target_record->ap_change : 0;
            }
            if (g_Battle.active_battler < 3) {
                if (g_Game.members[g_Battle.active_battler].chr.stats.max_ap <
                    g_Game.members[g_Battle.active_battler].chr.ap + drain_value) {
                    g_Battle.action->drain_flags |= BATTLE_DRAIN_FLAG_AP_OVERFLOW;
                }
                gained = Char_AddPoints(&g_Game.members[g_Battle.active_battler].chr.ap,
                                        g_Game.members[g_Battle.active_battler].chr.stats.max_ap, drain_value);
            } else {
                if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_ap <
                    ENEMY_COMBATANT(g_Battle.active_battler).ap + drain_value) {
                    g_Battle.action->drain_flags |= BATTLE_DRAIN_FLAG_AP_OVERFLOW;
                }
                gained = Char_AddPoints(&ENEMY_COMBATANT(g_Battle.active_battler).ap,
                                        ENEMY_COMBATANT(g_Battle.active_battler).stats.max_ap, drain_value);
            }
            Battle_QueueActionEffect(-gained, g_BattleActiveBattler_nv);
        }
        g_Battle.action->drain_flags = 0;
    }
}

/* func_8009DA94 */
MATCH static void Battle_DealNoDamage(void) {
    Battle_MarkDamageApplied();
}

/* FAKE: the call arguments are read into locals first and the barrier keeps the
 * type-0xFFFF materialization out of the load-delay path, so it lands in the
 * jal delay slot as retail has it.
 */
/* func_8009DAB4 */
MATCH static void Battle_CastNueStomp(void) {
    /* FAKE: retail keeps the enemy row index in v0. */
    FAKE_REG(u32, enemy_index, "v0");
    u8  battler;
    u16 value;
    u8  battler_index;
    u8  selection_type;
    s16 res;

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value = g_Game.members[battler].chr.stats.power;
    } else {
        enemy_index = battler - 3u;
        value       = g_BattleEnemyBattlers[enemy_index].stats.power;
    }
    g_BattleCalcAttackerPower = value;
    switch
        RANDOM_MASK(3) {
            case 0: {
                u16* cell = (u16*)&g_BattleCalcAttackerPower;
                *cell     = (*cell >> 1);
                break;
            }
            case 3: {
                volatile u16* cell = &g_BattleCalcAttackerPower;
                u16           half = *cell;
                *cell              = half + (half >> 1);
                break;
            }
        }
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    res                               = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = res;
}

/* Non-volatile view of the battler selection index (0x80146394): battle_15.h
 * declares it volatile, whose byte load cannot feed the index arithmetic
 * without an extra mask. */

/* func_8009DBA4 */
MATCH static void Battle_CastThunderStrike(void) {
    u32 index;
    u16 base;
    s16 value;

    g_Battle.target_record->hp_change = Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, ELEM_ELECTRIC);
    index                             = g_Battle.target;
    if (index < 3u) {
        base = g_Game.members[index].chr.hp;
    } else {
        base = ENEMY_COMBATANT(index).hp;
    }
    value = g_Battle.target_record->hp_change;
    if ((value < base) && (value != 0)) {
        Battle_TryAddStatus(STATUS_PARALYZED);
    }
}

/* func_8009DC6C */
MATCH static void Battle_CastBoneDart(void) {
    Battle_ApplyHalfDamageAnim(0x20);
}

/* func_8009DCC8 */
MATCH void Battle_ApplyAbilityDamage(void) {
    s32 index;
    u8  battler_index;
    u8  selection_type;
    u8  base_value;

    index                             = g_Battle.action_id;
    battler_index                     = *(u8*)(void*)&g_Battle.active_battler;
    selection_type                    = *(u8*)(void*)&g_Battle.target;
    /* kept: the volatile table read changes the retail register schedule. */
    base_value                        = ((Ability*)g_Abilities)[index].power;
    g_Battle.target_record->hp_change = Battle_RollActionDamage(battler_index, selection_type, base_value, 0);
}

/* func_8009DD20 */
MATCH static void Battle_CurePoison(void) {
    Battle_CureStatus(g_Battle.target, STATUS_POISONED);
    Battle_MarkDamageApplied();
}

/* func_8009DD50 */
MATCH static void Battle_CastWhelpBreath(void) {
    s16              value;
    BattlePanelTask* panel;

    if (g_Game.members[g_Battle.active_battler].chr.character_id == CHAR_ID_WHELP) {
        Battle_MarkDamageApplied();
        ((BattlePanelTask*)g_Battle.target_record)->x.signed_value =
            HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    } else {
        value = Battle_RollHPDamage(3) - ENEMY_COMBATANT(g_Battle.target).stats.defense;
        ((BattlePanelTask*)g_Battle.target_record)->x.signed_value = value;
    }
    panel = (BattlePanelTask*)g_Battle.target_record;
    CLAMP_MIN(panel->x.signed_value, 0);
}

/* func_8009DE18 */
MATCH void Battle_ApplyHeal(void) {
    g_Battle.target_record->hp_change = Battle_CalcHeal(g_Battle.active_battler, g_Battle.target);
}

/* Sets the action target's hp change to -20, a heal of 20. */
/* func_8009DE50 */
MATCH static void Battle_Heal20HP(void) {
    g_Battle.target_record->hp_change = -20;
}

/* Sets the panel task's x half to -40. */
/* func_8009DE64 */
MATCH static void Battle_Heal40HP(void) {
    g_Battle.target_record->hp_change = -40;
}

/* Sets the panel task's x half to -100. */
/* func_8009DE78 */
MATCH static void Battle_Heal100HP(void) {
    g_Battle.target_record->hp_change = -100;
}

/* Active battle-selection record head (0x80146394). */

/* func_8009DE8C */
MATCH void Battle_HealFullHP(void) {
    BattleTargetSelection* ctx;
    u32                    sel;
    u16                    value;
    s64                    negated;

    ctx = (BattleTargetSelection*)&g_Battle.target;
    sel = ctx->sel;
    if (BATTLER_IS_PLAYER(sel)) {
        g_Battle.target_record->hp_change = Seam_NegUnsignedToS16(g_Game.members[sel].chr.stats.max_hp);
    } else {
        value = ENEMY_COMBATANT(sel).stats.max_hp;
        if (value == 0xFFFFu) {
            g_Battle.target_record->hp_change = -1;
            ENEMY_COMBATANT(ctx->sel).turn.target_flags |= BATTLE_HIT_HP_MAX;
            return;
        }
        /* Negation materialized first, matching the original's evaluation order. */
        /* FAKE: scheduler rows j-target/negu/tail need s64 temp;
         * plain/s32/s16/order/hi-lo ladders miss. */
        negated = (g_Battle.target_record->hp_change = Seam_NegUnsignedToS16(value));
    }
}

/* func_8009DF70 */
MATCH static void Battle_CureStatusChance(void) {
    g_Battle.target_record->hp_change = -5;
    if (RANDOM_MASK(0x7F) < 0x27) {
        Battle_CureStatus(g_Battle.target, 0x68);
    }
}

/* func_8009DFBC */
MATCH static void Battle_ItemCurePoison(void) {
    Battle_CureStatus(g_Battle.target, STATUS_POISONED);
    Battle_MarkDamageApplied();
}

/* func_8009DFEC */
MATCH static void Battle_CureBlindness(void) {
    Battle_CureStatus(g_Battle.target, STATUS_BLIND);
    Battle_MarkDamageApplied();
}

/* func_8009E01C */
MATCH static void Battle_CurePetrification(void) {
    Battle_CureStatus(g_Battle.target, STATUS_PETRIFIED);
    Battle_MarkDamageApplied();
}

/* func_8009E04C */
MATCH static void Battle_CureAilments(void) {
    Battle_CureStatus(g_Battle.target, 0xBFC);
    Battle_MarkDamageApplied();
}

/* Battler status words, one u16 per 0x140-byte player row. */
/* Battler status words, one u16 per 0x118-byte enemy row. */

/* func_8009E07C */
MATCH static void Battle_ReviveOneHP(void) {
    volatile u8* state;
    s32          battler;
    u16          status;

    battler = LOBU(g_Battle.target);
    if (battler < 3u) {
        status = g_Game.members[battler].chr.status & STATUS_KO;
    } else {
        battler -= 3;
        status = g_BattleEnemyBattlers[battler].status & STATUS_KO;
    }
    if (status != 0) {
        state                             = &g_Battle.target;
        g_Battle.target_record->hp_change = -1;
        Battle_CureStatus(*state, STATUS_KO);
        if (*state < 3u) {
            g_Battle.living_party_count += 1;
        } else {
            g_Battle.living_enemy_count += 1;
        }
    } else {
        g_Battle.target_record->hp_change = 0;
    }
}

/* func_8009E184 */
MATCH static void Battle_CastChlorine(void) {
    Battle_ApplyHalfDamageAnim(0x80);
}

/* @calls Battle_ApplyStatChange with argument 0
 */
/* func_8009E1E0 */
MATCH static void Battle_ChangePower(void) {
    Battle_ApplyStatChange(0);
}

/* func_8009E200 */
MATCH static void Battle_Heal20AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -0x14;
}

/* func_8009E224 */
MATCH static void Battle_Heal100AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -0x64;
}

/* Takes a fifth of the target's HP and gives it to the active battler. */
/* func_8009E248 */
MATCH static void Battle_DrainHP(void) {
    s16 gained;

    if (!(Battle_PickAbility(g_Battle.active_battler, g_Battle.target) & BYTE_MASK)) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Game.members[g_Battle.target].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
                g_Battle.target_record->hp_change = 0;
            } else {
                g_Battle.target_record->hp_change = g_Game.members[g_Battle.target].chr.hp / 5;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            g_Battle.target_record->hp_change = 0;
        } else {
            g_Battle.target_record->hp_change = ENEMY_COMBATANT(g_Battle.target).hp / 5;
        }
        g_Battle.action->drain_flags = 1;
        if (Seam_DeferDrainApply()) {
            return;
        }
        if (g_Battle.active_battler < 3) {
            if (g_Game.members[g_Battle.active_battler].chr.stats.max_hp <
                g_Game.members[g_Battle.active_battler].chr.hp + g_Battle.target_record->hp_change) {
                g_Battle.action->drain_flags |= 4;
            }
            gained = Char_AddPoints(&g_Game.members[g_Battle.active_battler].chr.hp,
                                    g_Game.members[g_Battle.active_battler].chr.stats.max_hp,
                                    g_Battle.target_record->hp_change);
        } else {
            if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp <
                ENEMY_COMBATANT(g_Battle.active_battler).hp + g_Battle.target_record->hp_change) {
                g_Battle.action->drain_flags |= 4;
            }
            gained = Char_AddPoints(&ENEMY_COMBATANT(g_Battle.active_battler).hp,
                                    ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp,
                                    g_Battle.target_record->hp_change);
        }
        Battle_QueueAction(-gained, g_BattleActiveBattler_nv);
        g_Battle.action->drain_flags = 0;
        return;
    }
    g_Battle.target_record->target_flags = 1;
}

/* Takes a fifth of the target's AP and gives it to the active battler. */
/* func_8009E500 */
MATCH void Battle_DrainAP(void) {
    s16 gained;

    if (!(Battle_PickAbility(g_Battle.active_battler, g_Battle.target) & BYTE_MASK)) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Game.members[g_Battle.target].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
                g_Battle.target_record->ap_change = 0;
            } else {
                g_Battle.target_record->ap_change = g_Game.members[g_Battle.target].chr.ap / 5;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            g_Battle.target_record->ap_change = 0;
        } else {
            g_Battle.target_record->ap_change = ENEMY_COMBATANT(g_Battle.target).ap / 5;
        }
        g_Battle.action->drain_flags         = 2;
        g_Battle.target_record->target_flags = 2;
        if (Seam_DeferDrainApply()) {
            return;
        }
        if (g_Battle.active_battler < 3) {
            if (g_Game.members[g_Battle.active_battler].chr.stats.max_ap <
                g_Game.members[g_Battle.active_battler].chr.ap + g_Battle.target_record->ap_change) {
                g_Battle.action->drain_flags |= 8;
            }
            gained = Char_AddPoints(&g_Game.members[g_Battle.active_battler].chr.ap,
                                    g_Game.members[g_Battle.active_battler].chr.stats.max_ap,
                                    g_Battle.target_record->ap_change);
        } else {
            if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_ap <
                ENEMY_COMBATANT(g_Battle.active_battler).ap + g_Battle.target_record->ap_change) {
                g_Battle.action->drain_flags |= 8;
            }
            gained = Char_AddPoints(&ENEMY_COMBATANT(g_Battle.active_battler).ap,
                                    ENEMY_COMBATANT(g_Battle.active_battler).stats.max_ap,
                                    g_Battle.target_record->ap_change);
        }
        Battle_QueueActionEffect(-gained, g_BattleActiveBattler_nv);
        g_Battle.action->drain_flags = 0;
        return;
    }
    g_Battle.target_record->target_flags = 2;
}

/* @calls Battle_ApplyStatChange with argument 1
 */
/* func_8009E7C4 */
MATCH static void Battle_ChangeDefense(void) {
    Battle_ApplyStatChange(1);
}

/* @calls Battle_ApplyStatChange with argument 2
 */
/* func_8009E7E4 */
MATCH static void Battle_ChangeAgility(void) {
    Battle_ApplyStatChange(2);
}

/* @calls Battle_InflictStatus with argument 0x40
 */
/* func_8009E804 */
MATCH static void Battle_InflictSleep(void) {
    Battle_InflictStatus(STATUS_SLEEPING);
}

/* @calls Battle_InflictStatus with argument 0x20
 */
/* func_8009E824 */
MATCH static void Battle_InflictConfusion(void) {
    Battle_InflictStatus(STATUS_CONFUSED);
}

/* Base halfwords, one u16 per 0x140-byte player row. */
/* Value halfwords, one u16 per 0x140-byte player row. */

/* func_8009E844 */
MATCH static void Battle_ReviveQuarterHP(void) {
    volatile u8* slot;
    u8           battler;
    u16          base;

    slot    = &g_Battle.target;
    battler = LOBU(*slot);
    if (BATTLER_IS_PLAYER(battler)) {
        base = g_Game.members[battler].chr.status;
        HOOK_REVIVE_IF(base, g_Battle.active_battler, battler, {
            battler = LOBU(*slot);
            if (BATTLER_IS_PLAYER(battler)) {
                g_Battle.target_record->hp_change = (-g_Game.members[battler].chr.stats.max_hp >> 2);
                g_Battle.living_party_count++;
            } else {
                g_Battle.target_record->hp_change = (-ENEMY_COMBATANT(battler).stats.max_hp >> 2);
                g_Battle.living_enemy_count++;
            }
            Battle_CureStatus(g_Battle.target, STATUS_KO);
            return;
        });
        g_Battle.target_record->target_flags = 1;
    }
}

/* Battler status words, one u16 per 0x140-byte player row. */

/* func_8009E98C */
MATCH static void Battle_ReviveFullHP(void) {
    volatile u8* state;
    s32          battler;
    s32          selection;

    state   = &g_Battle.target;
    battler = LOBU(*state);
    if (battler < 3u) {
        if (HAS_STATUS(g_Game.members[battler], STATUS_KO)) {
            selection                         = -10000;
            g_Battle.target_record->hp_change = selection;
            /* FAKE: retail schedules the call arguments after the count store. */
            do {
                g_BattleLivingPartyCount += 1;
            } while (0);
            Battle_CureStatus(*state, STATUS_KO);
            return;
        }
        g_Battle.target_record->hp_change = 0;
    }
}

/* D_800B45E0 */
static u8 g_BattleItemEffectIds[BATTLE_ITEM_EFFECT_ID_COUNT] = {
    0x00, 0x08, 0x08, 0x09, 0x0A, 0x0B, 0x0A, 0x14, 0x15, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x54,
    0x2C, 0x2D, 0x2E, 0x7B, 0x00, 0x31, 0x32, 0x33, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x61, 0x5F, 0x00, 0x55, 0x0C, 0x00, 0x00, 0x0A, 0x08, 0x55, 0x76, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4D, 0x08, 0x34, 0x09, 0x50, 0x2C, 0x4E, 0x7D,
    0x4E, 0x4F, 0x4D, 0x08, 0x0D, 0x50, 0x4E, 0x14, 0x7D, 0x52, 0x53, 0x4F, 0x54, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x55, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B4640 */
static u8 g_BattleWeaponEffectIds[BATTLE_WEAPON_EFFECT_ID_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36,
    0x00, 0x00, 0x00, 0x37, 0x00, 0x2E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x34, 0x39, 0x00,
    0x3A, 0x3B, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B469C */
static u8 g_BattleArmorEffectIds[BATTLE_ARMOR_EFFECT_ID_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B46E4 */
static u8 g_BattleAccessoryEffectIds[BATTLE_ACCESSORY_EFFECT_ID_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B470C */
u8* g_BattleCategoryEffectIds[ITEM_STANDARD_CATEGORY_COUNT] = {g_BattleItemEffectIds, g_BattleWeaponEffectIds,
                                                               g_BattleArmorEffectIds, g_BattleAccessoryEffectIds};
/* D_800B471C */
PORT(const)
Callback g_BattleItemEffects[BATTLE_ITEM_EFFECT_COUNT]              = {Battle_DealNoDamage,
                                                                       Battle_CastNueStomp,
                                                                       Battle_CastThunderStrike,
                                                                       Battle_CastBoneDart,
                                                                       Battle_ApplyAbilityDamage,
                                                                       Battle_CurePoison,
                                                                       Battle_CastWhelpBreath,
                                                                       Battle_ApplyHeal,
                                                                       Battle_Heal20HP,
                                                                       Battle_Heal40HP,
                                                                       Battle_Heal100HP,
                                                                       Battle_HealFullHP,
                                                                       Battle_CureStatusChance,
                                                                       Battle_ItemCurePoison,
                                                                       Battle_CureBlindness,
                                                                       Battle_CurePetrification,
                                                                       Battle_CureAilments,
                                                                       Battle_ReviveOneHP,
                                                                       Battle_CastChlorine,
                                                                       Battle_ChangePower,
                                                                       Battle_Heal20AP,
                                                                       Battle_Heal100AP,
                                                                       Battle_DrainHP,
                                                                       Battle_DrainAP,
                                                                       Battle_ChangeDefense,
                                                                       Battle_ChangeAgility,
                                                                       Battle_InflictSleep,
                                                                       Battle_InflictConfusion,
                                                                       Battle_ReviveQuarterHP,
                                                                       Battle_ReviveFullHP,
                                                                       Battle_CastBlind,
                                                                       Battle_DealHalfWeaponDamage,
                                                                       Battle_CastSnap,
                                                                       Battle_CastAirRaid,
                                                                       Battle_CastShadowwalk,
                                                                       Battle_CastCharge,
                                                                       Battle_CastChill,
                                                                       Battle_ChangeIntelligence,
                                                                       Battle_CastRiskyBlow,
                                                                       Battle_DealActionElementDamage,
                                                                       Battle_CastMindSword,
                                                                       Battle_CastFlyingKick,
                                                                       Battle_CastAura,
                                                                       Battle_InflictSilence,
                                                                       Battle_CastQuake,
                                                                       Battle_CastTyphoon,
                                                                       Battle_CastLightning,
                                                                       Battle_HalveDamage,
                                                                       Battle_CastMight,
                                                                       Battle_CastInferno,
                                                                       Battle_CastBlizzard,
                                                                       Battle_CastSirocco,
                                                                       Battle_CastFlare,
                                                                       Battle_CastProtect,
                                                                       Battle_CastWeaken,
                                                                       Battle_CastFireblast,
                                                                       Battle_CastCyclone,
                                                                       Battle_CastSilence,
                                                                       Battle_CastJolt,
                                                                       Battle_CastHeal,
                                                                       Battle_CastSimoon,
                                                                       Battle_CastBarrier,
                                                                       Battle_CastBonebreak,
                                                                       Battle_DealQuarterWeaponDamage,
                                                                       Battle_ThirdHPDamage,
                                                                       Battle_FullHPDamage,
                                                                       Battle_HalfHPDamage,
                                                                       Battle_InflictParalysis,
                                                                       Battle_CastFrostStrike,
                                                                       Battle_InflictBlindness,
                                                                       Battle_InflictPoison,
                                                                       Battle_CastHowling,
                                                                       Battle_CastRest,
                                                                       Battle_DealMultiHitDamage,
                                                                       Battle_CastInfluence,
                                                                       Battle_CastWeretiger,
                                                                       Battle_CastSnooze,
                                                                       Battle_Heal1HP,
                                                                       Battle_Heal80HP,
                                                                       Battle_Heal240HP,
                                                                       Battle_Heal5AP,
                                                                       Battle_Heal40AP,
                                                                       Battle_UseAngler,
                                                                       Battle_CastMyollnir,
                                                                       Battle_FullRestore,
                                                                       Battle_Heal5HP,
                                                                       Battle_DoNothing,
                                                                       Battle_CastCharm,
                                                                       Battle_CastBackhand,
                                                                       Battle_CastTsunami,
                                                                       Battle_CastOvum,
                                                                       Battle_InflictInstantDeath,
                                                                       Battle_CastJump,
                                                                       Battle_CastDouse,
                                                                       Battle_CastTarget,
                                                                       Battle_DoubleRewards,
                                                                       Battle_CastIntimidate,
                                                                       Battle_StopTurns,
                                                                       Battle_CastWardOfLight,
                                                                       Battle_CastTimedBlow,
                                                                       Battle_CastSacrifice,
                                                                       Battle_CastCure,
                                                                       Battle_CastTransfer,
                                                                       Battle_CastSuperCombo,
                                                                       Battle_CastMagicBall,
                                                                       Battle_CastBoneDance,
                                                                       Battle_CastDisembowel,
                                                                       Battle_GrantReprisal,
                                                                       Battle_CastFocus,
                                                                       Battle_CastMeditation,
                                                                       Battle_GrantAlwaysHits,
                                                                       Battle_CastSanctuary,
                                                                       Battle_CastTornado,
                                                                       Battle_GrantDamageImmunity,
                                                                       Battle_CastDepress,
                                                                       Battle_CastKyrie,
                                                                       Battle_CastFullHPBreath,
                                                                       Battle_CastMonopolize,
                                                                       Battle_UseMandrake,
                                                                       Battle_CastLastResort,
                                                                       Battle_CastGloom,
                                                                       Battle_CastBerserk,
                                                                       Battle_CastVenom,
                                                                       Battle_CastDeath,
                                                                       Battle_CastDragonBreath,
                                                                       Battle_InflictInkBlindness,
                                                                       Battle_LeechPowerDrain,
                                                                       Battle_CastDemonbane,
                                                                       Battle_CastParalyzer,
                                                                       Battle_CastNoting};
/* D_800B4924 */
s8       g_BattleSuperComboWeights[BATTLE_SUPER_COMBO_WEIGHT_COUNT] = {
    0x05, 0x05, 0x05, 0x04, 0x04, 0x04, 0x03, 0x03,
};

/* Merged from battle_spell_effects.c */
/* The spell effects: the casts, the fixed damage and heal effects. */

/* func_8009EA30 */
MATCH void Battle_CastBlind(void) {
    Battle_ApplyHalfDamageAnim(0x8);
}

/* func_8009EA8C */
MATCH void Battle_DealHalfWeaponDamage(void) {
    s16 saved_value;
    saved_value = Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON) >> 1;
    g_Battle.target_record->hp_change = saved_value;
}

/* func_8009EACC */
MATCH void Battle_CastSnap(void) {
    volatile u16* flags;
    s16           result;
    u32           saved_value;

    flags = &g_BattleState;
    /* FAKE: the block holds these two stores in place. */
    do {
        *flags |= BATTLE_STATE_DAMAGE_APPLIED;
        saved_value = g_BattleActiveBattler;
    } while (0);
    result                            = Battle_CalcDamage(saved_value, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = (result >> 1) + 1;
}

/* func_8009EB28 */
MATCH void Battle_CastAirRaid(void) {
    volatile u16* flagp;
    volatile u8*  battlerp;
    volatile u16* scaledp;
    u16           flag;
    u32           battler;
    u16           base;
    /* FAKE: retail keeps the loaded scaled halfword in v0. */
    FAKE_REG(s32, scaled, "v0");
    /* FAKE: retail keeps the shift result in v1. */
    FAKE_REG(s32, shifted, "v1");
    u8  battler_check;
    u8  selection;
    s16 value;

    flagp   = &g_Battle.flags;
    flag    = *flagp;
    battler = g_Battle.active_battler;
    *flagp  = flag | BATTLE_STATE_DAMAGE_APPLIED;
    if (BATTLER_IS_PLAYER(battler)) {
        base                       = g_Game.members[battler].chr.stats.power;
        g_BattleCalcStats[1].power = base;
    } else {
        /* FAKE: retail computes the enemy row index in v0, the row offset in v1. */
        FAKE_REG(u32, enemy, "v0") = battler - 3;
        base                       = g_BattleEnemyBattlers[enemy].stats.power;
        g_BattleCalcStats[1].power = base;
    }
    battlerp                          = &g_Battle.active_battler;
    battler_check                     = *battlerp;
    scaledp                           = &g_BattleCalcStats[1].power;
    scaled                            = *scaledp;
    shifted                           = scaled >> 2;
    selection                         = g_Battle.target;
    *scaledp                          = scaled + shifted;
    value                             = Battle_CalcDamage(battler_check, selection, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = value;
    if (value != 0 && (Battle_PickAbility(*battlerp, g_Battle.target) & BYTE_MASK) == 0) {
        Battle_RestoreQueuedItem(g_Battle.target);
        Battle_CancelTurn(g_Battle.target);
    }
}

/* func_8009EC48 */
MATCH void Battle_CastShadowwalk(void) {
    volatile u16* p_flag;
    u16           flag;
    u16           saved;
    u32           slot;
    u8            slot_arg;
    u8            type_arg;

    slot = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(slot)) {
        saved = g_Game.members[slot].chr.status & STATUS_BLIND;
        g_Game.members[slot].chr.status &= ~STATUS_BLIND;
    } else {
        saved = ENEMY_COMBATANT(slot).status & STATUS_BLIND;
        ENEMY_COMBATANT(slot).status &= ~STATUS_BLIND;
    }
    p_flag                        = &g_BattleState;
    flag                          = *p_flag;
    g_BattleCalcStats[1].accuracy = 0x64;
    *p_flag                       = flag | BATTLE_STATE_CRITICAL;
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        slot_arg = g_BattleActiveBattler;
    } while (0);
    type_arg                          = g_BattleTarget;
    g_Battle.target_record->hp_change = Battle_CalcDamage(slot_arg, type_arg, BATTLE_ELEMENT_FROM_WEAPON);
    slot                              = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(slot)) {
        g_Game.members[slot].chr.status |= saved;
        return;
    }
    ENEMY_COMBATANT(slot).status |= saved;
}

/* func_8009EDB4 */
MATCH void Battle_CastCharge(void) {
    volatile u16* flags;
    u16           flag_value;
    u32           action;
    s32           slot;
    s32           enemy_slot;
    u8            battler_index;
    u8            selection_type;
    s16           result;
    u16           raw;
    u8            level;

    flags      = &g_Battle.flags;
    flag_value = *flags;
    /* FAKE: non-volatile alias of g_Battle.active_battler; the volatile read emits an andi
     * after lbu that retail does not carry. */
    slot       = g_Battle.active_battler;
    *flags     = flag_value | BATTLE_STATE_DAMAGE_APPLIED;
    if (slot < 3u) {
        action = g_SaveData.characters[g_CharSlot[g_Game.members[slot].chr.character_id]].base.power;
    } else {
        enemy_slot = slot - 3;
        action     = g_BattleEnemyBattlers[enemy_slot].base.power;
    }
    raw = g_BattleCalcStats[1].agility;
    if (((raw >> 1) + 0x1E) >= 0x65) {
        level                         = 0x64;
        g_BattleCalcStats[1].accuracy = level;
    } else {
        level                         = ((raw >> 1) + 0x1E);
        g_BattleCalcStats[1].accuracy = level;
    }
    g_BattleCalcStats[1].power = 0;
    Char_AddStat(&g_BattleCalcStats[1].power, action + g_BattleCalcStats[1].defense);
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    result                            = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = result;
}

/* func_8009EECC */
MATCH void Battle_CastChill(void) {
    g_Battle.target_record->hp_change = Battle_RollActionDamage(g_Battle.active_battler, g_Battle.target, 0x14, 0);
}

/* @calls Battle_ApplyStatChange with argument 3
 */
/* func_8009EF08 */
MATCH void Battle_ChangeIntelligence(void) {
    Battle_ApplyStatChange(3);
}

/* on a 1-in-4 roll sets the panel event flag and kicks off the
 *           effect call for the active pair, storing the returned id;
 *           otherwise marks the panel record and runs the fallback effect
 *           path.
 * FAKE: the volatile halfword load keeps the argument load ahead of it, and the
 * plain store lets the halfword write fill the call delay slot.
 */
/* func_8009EF28 */
MATCH void Battle_CastRiskyBlow(void) {
    u16 flag_value;
    /* FAKE: pin the halfword address to v0. */
    FAKE_REG(volatile u16*, half, "v0");
    BattleTurn* record;
    u16         updated;
    u8          battler_index;
    u8          selection_type;

    if (RANDOM_MASK(0x7F) < 0x20) {
        battler_index  = g_BattleActiveBattler;
        half           = (u16*)&g_Battle.flags;
        flag_value     = *half;
        selection_type = g_Battle.target;
        updated        = flag_value | BATTLE_STATE_CRITICAL;
        *(u16*)half    = updated;
        g_Battle.target_record->hp_change =
            Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
        return;
    }
    record               = g_Battle.target_record;
    record->target_flags = 1;
    Battle_QueueAction(0, g_Battle.target);
    Battle_MarkDamageApplied();
}

/* func_8009EFB8 */
MATCH void Battle_DealActionElementDamage(void) {
    u16 index;
    u8  battler_index;
    u16 mask;
    u8  selection_type;

    index                             = g_Battle.action_id;
    battler_index                     = g_Battle.active_battler;
    mask                              = g_AbilityTraits[index].mask & ELEM_ALL;
    selection_type                    = g_Battle.target;
    g_Battle.target_record->hp_change = Battle_CalcDamage(battler_index, selection_type, mask);
}

/* Non-volatile view of the selected battler index (0x80146374): battle_15.h
 * declares it volatile, whose byte load cannot feed the index arithmetic
 * without an extra mask. */

/* FAKE: the call arguments are read into locals first and the barrier keeps the
 * 0xFFFF materialization out of the load-delay path, so it lands in the jal
 * delay slot as retail has it.
 */
/* func_8009F010 */
MATCH void Battle_CastMindSword(void) {
    /* FAKE: retail keeps the enemy row index in v0. */
    FAKE_REG(s32, enemy_index, "v0");
    u8  index;
    u16 value;
    u8  battler_index;
    u8  selection_type;
    s16 selection;

    index = LOBU(g_Battle.active_battler);
    if (index < 3) {
        value = g_Game.members[index].chr.stats.intelligence;
    } else {
        enemy_index = index - 3;
        value       = g_BattleEnemyBattlers[enemy_index].stats.intelligence;
    }
    g_BattleCalcAttackerPower = value;
    battler_index             = g_BattleActiveBattler;
    selection_type            = g_Battle.target;
    /* FAKE: keeps the 0xFFFF load in the jal delay slot. */
    FAKE_ORDER_FENCE();
    selection                         = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = selection;
}

/* func_8009F0A4 */
MATCH void Battle_CastFlyingKick(void) {
    volatile u16* flags;
    u16           flag_value;
    u32           action;
    s32           slot;
    s32           enemy_slot;
    u8            battler_index;
    u8            selection_type;
    s16           result;
    u16           raw;
    u8            level;

    flags      = &g_Battle.flags;
    flag_value = *flags;
    /* FAKE: non-volatile alias of g_Battle.active_battler; the volatile read emits an andi
     * after lbu that retail does not carry. */
    slot       = g_Battle.active_battler;
    *flags     = flag_value | BATTLE_STATE_DAMAGE_APPLIED;
    if (slot < 3u) {
        action = g_SaveData.characters[g_CharSlot[g_Game.members[slot].chr.character_id]].base.power;
    } else {
        enemy_slot = slot - 3;
        action     = g_BattleEnemyBattlers[enemy_slot].base.power;
    }
    raw = g_BattleCalcStats[1].agility;
    if (((raw >> 1) + 0x1E) >= 0x65) {
        level                         = 0x64;
        g_BattleCalcStats[1].accuracy = level;
    } else {
        level                         = ((raw >> 1) + 0x1E);
        g_BattleCalcStats[1].accuracy = level;
    }
    g_BattleCalcStats[1].power = 0;
    Char_AddStat(&g_BattleCalcStats[1].power, action + g_BattleCalcStats[1].agility);
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    result                            = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = result;
}

/* FAKE: the call arguments are read into locals first and the barrier keeps the
 * type-0x20 materialization out of the load-delay path, so it lands in the jal
 * delay slot as retail has it.
 */
/* func_8009F1BC */
MATCH void Battle_CastAura(void) {
    u8  battler;
    u16 value;
    u8  battler_index;
    u8  selection_type;
    s16 res;

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value = g_Game.members[battler].chr.stats.power * 2;
    } else {
        value = ENEMY_COMBATANT(battler).stats.power * 2;
    }
    g_BattleCalcAttackerPower = value;
    battler_index             = g_BattleActiveBattler;
    selection_type            = g_Battle.target;
    /* FAKE: keeps the type-0x20 materialization in the jal delay slot. */
    FAKE_ORDER_FENCE();
    res                               = Battle_CalcDamage(battler_index, selection_type, ELEM_HOLY);
    g_Battle.target_record->hp_change = res;
}

/* @calls Battle_InflictStatus with argument 0x10
 */
/* func_8009F258 */
MATCH void Battle_InflictSilence(void) {
    Battle_InflictStatus(STATUS_SILENCED);
}

/* func_8009F278 */
MATCH void Battle_CastQuake(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_QUAKE;
    Battle_ApplyAbilityDamage();
}

/* func_8009F2B0 */
MATCH void Battle_CastTyphoon(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_TYPHOON;
    Battle_ApplyAbilityDamage();
}

/* func_8009F2E8 */
MATCH void Battle_CastLightning(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_LIGHTNING;
    Battle_ApplyAbilityDamage();
}

/* runs the shared panel update and sets the 0x200 flag on the
 * selected entry's flags_04: the local battler record while the
 * local count g_Battle.active_battler is under 3, otherwise the enemy battler row.
 */
/* func_8009F320 */
MATCH void Battle_HalveDamage(void) {
    Battle_MarkDamageApplied();

    if (BATTLER_IS_PLAYER(SEAM_EXPR(g_Battle.active_battler, g_Battle.target))) {
        g_Game.members[g_Battle.target].u.turn.action_flags.value |= BATTLER_ACTION_DAMAGE_HALVED;
        return;
    }

    ENEMY_COMBATANT(g_Battle.target).turn.action_flags.value |= BATTLER_ACTION_DAMAGE_HALVED;
}

/* func_8009F3DC */
MATCH void Battle_CastMight(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_MIGHT;
    Battle_ApplyStatChange(0);
}

/* func_8009F414 */
MATCH void Battle_CastInferno(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_INFERNO;
    Battle_ApplyAbilityDamage();
}

/* func_8009F44C */
MATCH void Battle_CastBlizzard(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_BLIZZARD;
    Battle_ApplyAbilityDamage();
}

/* func_8009F484 */
MATCH void Battle_CastSirocco(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_SIROCCO;
    Battle_ApplyAbilityDamage();
}

/* func_8009F4BC */
MATCH void Battle_CastFlare(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_FLARE;
    Battle_ApplyAbilityDamage();
}

/* func_8009F4F4 */
MATCH void Battle_CastProtect(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_PROTECT;
    Battle_ApplyStatChange(1);
}

/* func_8009F52C */
MATCH void Battle_CastWeaken(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_WEAKEN;
    Battle_ApplyStatChange(1);
}

/* func_8009F564 */
MATCH void Battle_CastFireblast(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_FIREBLAST;
    Battle_ApplyAbilityDamage();
}

/* func_8009F59C */
MATCH void Battle_CastCyclone(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_CYCLONE;
    Battle_ApplyAbilityDamage();
}

/* func_8009F5D4 */
MATCH void Battle_CastSilence(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_SILENCE;
    Battle_InflictStatus(STATUS_SILENCED);
}

/* func_8009F60C */
MATCH void Battle_CastJolt(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_JOLT;
    Battle_ApplyAbilityDamage();
}

/* func_8009F644 */
MATCH void Battle_CastHeal(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_HEAL;
    Battle_ApplyHeal();
}

/* func_8009F67C */
MATCH void Battle_CastSimoon(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_SIMOON;
    Battle_ApplyAbilityDamage();
}

/* func_8009F6B4 */
MATCH void Battle_CastBarrier(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_BARRIER;
    Battle_HalveDamage();
}

/* func_8009F6EC */
MATCH void Battle_CastBonebreak(void) {
    volatile u16* flags;
    s16           result;
    u16           flag_value;
    u32           battler_index;

    flags                        = &g_BattleState;
    flag_value                   = *flags;
    g_BattleCalcStats[0].defense = 0;
    /* FAKE: the block holds these two stores in place. */
    do {
        *flags        = flag_value | BATTLE_STATE_DAMAGE_APPLIED;
        battler_index = g_BattleActiveBattler;
    } while (0);
    result                            = Battle_CalcDamage(battler_index, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = (result * 2);
    g_SaveData.bonebreak_timer.hours  = 5;
}

/* func_8009F758 */
MATCH void Battle_DealQuarterWeaponDamage(void) {
    if (g_Battle.action_type == BATTLE_ACTION_ABILITY && g_Battle.action_id == ABILITY_MIGHTY_CHOP) {
        g_Battle.flags |= BATTLE_STATE_DAMAGE_APPLIED;
    }
    LOH(g_BattleCalcStats[0].defense) = 0;
    g_Battle.target_record->hp_change =
        (Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON) / 4);
}

/* func_8009F7EC */
MATCH void Battle_ThirdHPDamage(void) {
    g_Battle.target_record->hp_change = Battle_RollHPDamage(3);
}

/* func_8009F814 */
MATCH void Battle_FullHPDamage(void) {
    g_Battle.target_record->hp_change = Battle_RollHPDamage(1);
}

/* func_8009F83C */
MATCH void Battle_HalfHPDamage(void) {
    g_Battle.target_record->hp_change = Battle_RollHPDamage(2);
}

/* func_8009F864 */
MATCH void Battle_InflictParalysis(void) {
    Battle_InflictStatus(STATUS_PARALYZED);
}

/* func_8009F884 */
MATCH void Battle_CastFrostStrike(void) {
    u8  mode;
    u16 base;
    u16 flags;
    s16 record;
    u8  battler_index;
    u8  selection_type;

    mode = LOBU(g_Battle.target);
    if (mode < 3u) {
        base  = g_Game.members[mode].chr.hp;
        flags = g_Game.members[mode].chr.status;
    } else {
        base  = ENEMY_COMBATANT(mode).hp;
        flags = ENEMY_COMBATANT(mode).status;
    }
    battler_index                                    = g_Battle.active_battler;
    selection_type                                   = g_Battle.target;
    ((BattleTurn*)g_Battle.target_record)->hp_change = Battle_CalcDamage(battler_index, selection_type, ELEM_FROST);
    record                                           = g_Battle.target_record->hp_change;
    if (record < base && !(flags & STATUS_SLEEPING) && record != 0) {
        Battle_TryAddStatus(STATUS_SLEEPING);
    }
}

/* func_8009F978 */
MATCH void Battle_InflictBlindness(void) {
    Battle_InflictStatus(STATUS_BLIND);
}

/* @calls Battle_InflictStatus with argument 0x80
 */
/* func_8009F998 */
MATCH void Battle_InflictPoison(void) {
    Battle_InflictStatus(STATUS_POISONED);
}

/* func_8009F9B8 */
MATCH void Battle_CastHowling(void) {
    Battle_MarkDamageApplied();
    Battle_TryAddStatus(STATUS_CONFUSED);
}

/* func_8009F9E0 */
MATCH void Battle_CastRest(void) {
    BattleTurn* ptr;

    g_Battle.target_record->target_flags |= BATTLE_HIT_AP;
    g_Battle.target_record->hp_change = -5;
    ptr                               = g_Battle.target_record;
    ptr->ap_change                    = -1;
}

/* func_8009FA20 */
MATCH void Battle_DealMultiHitDamage(void) {
    u8  battler;
    u16 value;
    /* FAKE: retail keeps the enemy index in v0 and the scaled row offset in v1. */
    FAKE_REG(u32, enemy_index, "v0");
    u8  battler_index;
    u8  selection_type;
    s16 res;

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value                      = g_Game.members[battler].chr.stats.power;
        g_BattleCalcStats[1].power = value;
    } else {
        enemy_index                = battler - 3u;
        value                      = g_BattleEnemyBattlers[enemy_index].stats.power;
        g_BattleCalcStats[1].power = value;
    }
    g_BattleCalcStats[1].power        = g_BattleCalcStats[1].power * 80 / PERCENT_FULL;
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    res                               = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = res;
}

/* func_8009FAE4 */
MATCH void Battle_CastInfluence(void) {
    volatile u16* flags;
    u16           value;
    u8            a;
    u8            b;

    flags                      = &g_Battle.flags;
    value                      = *flags;
    a                          = g_Battle.active_battler;
    b                          = g_Battle.target_selector;
    *flags                     = value | BATTLE_STATE_INFLUENCE;
    g_Battle.influence_battler = a;
    g_Battle.influence_target  = b;
    Battle_MarkDamageApplied();
}

/* Rebuilds the target's stats, then refreshes every party member's equipment, stats and battle scaling. */
/* func_8009FB38 */
MATCH void Battle_CastWeretiger(void) {
    Character* chr;
    u8*        dest;
    u8*        count;
    u8         battler;
    u8         index;

    Battle_MarkDamageApplied();
    battler = g_Battle.target;
    if (battler < 3) {
        dest = (u8*)&g_SaveData.characters[g_Game.members[battler].character_index];
        Char_RebuildStats((Character*)dest);
        index = 0;
        if (g_Battle.party_count != 0) {
            u8* rows;

            rows = g_Game.members[0].chr.name;
            do {
                s32 offset;

                offset     = index * sizeof(PartyMember);
                chr        = &g_SaveData.characters[g_Game.members[index].character_index];
                dest       = (u8*)(offset + (uptr)rows);
                dest[0x0E] = chr->equip.weapon;
                dest[0x0F] = chr->equip.shield;
                dest[0x10] = chr->equip.helmet;
                dest[0x11] = chr->equip.armor;
                dest[0x12] = chr->equip.accessories[0];
                dest[0x13] = chr->equip.accessories[1];
                memcpy(dest + 0x3C, &chr->stats, sizeof(Stats));
                index++;
            } while (index < g_Battle.party_count);
        }
        Battle_ApplyFormationStats();
        count = &g_Battle.party_count;
        index = 0;
        if (*count != 0) {
            do {
                BATTLE_COPY_MEMBER_BASE_STATS(index);
                index++;
            } while (index < *count);
        }
        Battle_ResetPartyStats();
        index = 0;
        if (g_Battle.party_count != 0) {
            do {
                Battle_RescaleStats(index);
                index++;
            } while (index < g_Battle.party_count);
        }
    }
}

/* func_8009FE10 */
MATCH void Battle_CastSnooze(void) {
    Battle_AddStatus(g_Battle.target, STATUS_SLEEPING);
    g_Battle.target_record->target_flags |= BATTLE_HIT_AP;
    g_Battle.target_record->hp_change = -0x14;
    g_Battle.target_record->ap_change = -4;
}

/* Sets the panel task's x half to -1. */
/* func_8009FE70 */
MATCH void Battle_Heal1HP(void) {
    g_Battle.target_record->hp_change = -1;
}

/* Sets the panel task's x half to -80. */
/* func_8009FE84 */
MATCH void Battle_Heal80HP(void) {
    g_Battle.target_record->hp_change = -80;
}

/* Sets the panel task's x half to -240. */
/* func_8009FE98 */
MATCH void Battle_Heal240HP(void) {
    g_Battle.target_record->hp_change = -240;
}

/* Sets the panel task's unk_08 byte to 2 and its y half to -5. */
/* func_8009FEAC */
MATCH void Battle_Heal5AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -5;
}

/* Sets the panel task's unk_08 byte to 2 and its y half to -40. */
/* func_8009FED0 */
MATCH void Battle_Heal40AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -0x28;
}

/* func_8009FEF4 */
MATCH void Battle_UseAngler(void) {
    BattleTurn* record;
    s16         value;

    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_QUAKE;
    value                = Battle_RollActionDamage(g_Battle.active_battler, g_Battle.target, g_QuakeAbilityPower, 0);
    ((BattleTurn*)g_Battle.target_record)->hp_change = value;
    record                                           = g_Battle.target_record;
    record->hp_change                                = (s16)(u16)record->hp_change / 2;
}

/* func_8009FF7C */
MATCH void Battle_CastMyollnir(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_MYOLLNIR;
    Battle_ApplyAbilityDamage();
}

/* func_8009FFB4 */
MATCH void Battle_FullRestore(void) {
    Battle_CureStatus(g_Battle.target, STATUS_AILMENT_MASK);
    Battle_HealFullHP();
}

/* Sets the panel task's x half to -5. */
/* func_8009FFE4 */
MATCH void Battle_Heal5HP(void) {
    g_Battle.target_record->hp_change = -5;
}

/* func_8009FFF8 */
MATCH void Battle_DoNothing(void) {
}

/* Merged from battle_ability_effects.c */
/* The ability effects: rewards, reprisal, always hits, damage immunity and death. */

/* func_800A0000 */
MATCH void Battle_CastCharm(void) {
    s32 index;
    u8  flags;

    Battle_MarkDamageApplied();
    index = g_Battle.target - 3;
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate != 0) {
        flags = g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].flags;
        if (!(flags & 0x1)) {
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].flags = flags | 0x1;
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate += 2;
        }
    }
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate != 0) {
        flags = g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].flags;
        if (!(flags & 0x1)) {
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[0x1].flags = flags | 1;
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate += 1;
        }
    }
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate >= 8U) {
        g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate = 7;
    }
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate >= 8U) {
        g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate = 7;
    }
}

/* func_800A0188 */
MATCH void Battle_CastBackhand(void) {
    BattleTurn* record;
    u8          mode;
    u16         base;

    g_Battle.target_record->hp_change =
        Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON);
    mode = LOBU(g_Battle.target);
    if (mode < 3u) {
        base = g_Game.members[mode].chr.hp;
    } else {
        base = ENEMY_COMBATANT(mode).hp;
    }
    record = *(BattleTurn**)&g_Battle.target_record;
    if (record->hp_change >= (s16)base) {
        record->hp_change = (base - 1);
    }
}

/* func_800A0244 */
MATCH void Battle_CastTsunami(void) {
    u8  battler;
    u16 base;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        battler = LOBU(g_Battle.target);
        if (BATTLER_IS_PLAYER(battler)) {
            base = g_Game.members[battler].chr.hp;
        } else {
            base = ENEMY_COMBATANT(battler).hp;
        }
        g_Battle.target_record->hp_change = (base >> 1);
    }
}

/* when the active battler has no pending action flag, clears its
 * rule counter (for the first three battlers) and refreshes the shared battle
 * display unless the input-mask query succeeds; otherwise marks the g_Battle.target_record
 * record as selected.
 */
/* func_800A02E8 */
MATCH void Battle_CastOvum(void) {
    u32 battler;

    battler = g_Battle.target;
    if (SEAM_EXPR(0, !BATTLER_IS_PLAYER(battler)) ||
        (g_Game.members[battler].u.turn.action_flags.value &
         (BATTLER_ACTION_DRAGON_FORM_QUEUED | BATTLER_ACTION_DRAGON_FORM)) == 0u) {
        if (BATTLER_IS_PLAYER(battler)) {
            g_Game.members[battler].status_counter = 0u;
        }
        if (Battle_TryAddStatus(STATUS_EGG) == 0u) {
            Battle_MarkDamageApplied();
            return;
        }
    }
    g_Battle.target_record->target_flags = 1;
}

/* func_800A0378 */
MATCH void Battle_InflictInstantDeath(void) {
    u32 mode;
    u16 base;
    u8  flag;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        mode = g_Battle.target;
        if (mode < 3u) {
            base = g_Game.members[mode].chr.hp;
        } else {
            base = ENEMY_COMBATANT(mode).hp;
        }
        g_Battle.target_record->hp_change = base;
    } else {
        flag                                 = 1;
        g_Battle.target_record->target_flags = flag;
    }
}

/* func_800A042C */
MATCH void Battle_CastJump(void) {
    u8  battler;
    u16 value;
    u8  battler_index;
    u8  target_selector;
    /* FAKE: the retail enemy row index is in v0 and the offset chain in v1. */
    FAKE_REG(u32, enemy_index, "v0");

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value = g_Game.members[battler].chr.stats.power;
    } else {
        enemy_index = battler - 3u;
        value       = g_BattleEnemyBattlers[enemy_index].stats.power;
    }
    g_BattleCalcAttackerPower = value;
    switch
        RANDOM_MASK(3) {
            case 0:
                LOHU(g_BattleCalcAttackerPower) >>= 1;
                break;
            case 1:
                LOHU(g_BattleCalcAttackerPower) = LOHU(g_BattleCalcAttackerPower);
                break;
            case 2:
                LOHU(g_BattleCalcAttackerPower) += LOHU(g_BattleCalcAttackerPower) >> 1;
                break;
            default:
                LOHU(g_BattleCalcAttackerPower) *= 2;
                break;
        }
    battler_index                     = g_Battle.active_battler;
    target_selector                   = g_Battle.target;
    g_Battle.target_record->hp_change = Battle_CalcDamage(battler_index, target_selector, 0xFFFFU);
}

/* func_800A0564 */
MATCH void Battle_CastDouse(void) {
    Battle_SetSelectionFlag(0x2000u);
}

/* func_800A0660 */
MATCH void Battle_CastTarget(void) {
    u8* battler;
    u8  type;
    u16 saved;
    u32 slot;

    slot = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(slot)) {
        saved = g_Game.members[slot].chr.status & STATUS_BLIND;
        g_Game.members[slot].chr.status &= ~STATUS_BLIND;
    } else {
        saved = ENEMY_COMBATANT(slot).status & STATUS_BLIND;
        ENEMY_COMBATANT(slot).status &= ~STATUS_BLIND;
    }
    battler                           = (u8*)&g_Battle.active_battler;
    g_BattleCalcStats[1].accuracy     = 0x64;
    slot                              = *battler;
    type                              = g_Battle.target;
    g_Battle.target_record->hp_change = Battle_CalcDamage(slot, type, BATTLE_ELEMENT_FROM_WEAPON) / 2;
    slot                              = *battler;
    if (BATTLER_IS_PLAYER(slot)) {
        g_Game.members[slot].chr.status |= saved;
        return;
    }
    ENEMY_COMBATANT(slot).status |= saved;
}

/* Enemy work halfword pair at +0x84 (stride 0x118, indexed by slot - 3). */

/* doubles the two selected enemy-row halfwords and clamps them to
 * 0xFFFF; it re-reads the selector before storing the second result.
 */
/* func_800A07D0 */
MATCH void Battle_DoubleRewards(void) {
    BattleTargetSelection* ctx;
    s32                    first_doubled;
    s32                    second_doubled;
    u16                    first;
    u16                    second;
    u32                    index;

    Battle_MarkDamageApplied();
    ctx           = (BattleTargetSelection*)&g_Battle.target;
    index         = ctx->sel - 3u;
    first         = g_BattleEnemyBattlers[index].zenny;
    second        = g_BattleEnemyBattlers[index].exp;
    first_doubled = first * 2;
    first         = first_doubled;
    if (first_doubled > 0xFFFF) {
        first = 0xFFFF;
    }
    second_doubled = second * 2;
    second         = second_doubled;
    if (second_doubled > 0xFFFF) {
        second = 0xFFFF;
    }
    g_BattleEnemyBattlers[index].zenny       = first;
    g_BattleEnemyBattlers[ctx->sel - 3u].exp = second;
}

/* func_800A0898 */
MATCH void Battle_CastIntimidate(void) {
    BattleTurn* record;

    ((BattleTurn*)g_Battle.target_record)->hp_change = 0;
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_MarkDamageApplied();
        Battle_RestoreQueuedItem(g_Battle.target);
        Battle_CancelTurn(g_Battle.target);
        return;
    }
    /* FAKE: volatile-drop cell read keeps the constant load ahead of
     * the pointer load, so the branch delay slot takes it. */
    record               = *(BattleTurn**)&g_Battle.target_record;
    record->target_flags = 1;
}

/* sets flag bit 0x10 on the player row named by g_Battle.target, marks
 * the battle sub-state byte 4, then walks selection slots from
 * g_Battle.turn_cursor-1 up to g_Battle.turn_count: each slot byte that is not
 * 0xFF is sent to Battle_RestoreQueuedItem and marked 0xFF.
 */
/* func_800A0920 */
MATCH void Battle_StopTurns(void) {
    s32 base;
    u32 slot;

    Battle_MarkDamageApplied();
    g_Game.members[g_Battle.target].u.turn.action_flags.volatile_value |= BATTLER_ACTION_SUPPRESSION_EXEMPT;
    base                 = g_Battle.turn_cursor - 1;
    g_Battle.action_lock = 4;
    slot                 = base & BYTE_MASK;
    HOOK_STOP_TURNS_RESTORE(g_Battle.turn_order, g_Battle.turn_count, base, slot, Battle_RestoreQueuedItem);
    if (SEAM_EXPR(g_Battle.turn_count >= slot, g_Battle.turn_count > slot)) {
        do {
            if (g_Battle.turn_order[slot] != GAME_NONE) {
                Battle_RestoreQueuedItem(slot);
                g_Battle.turn_order[slot] = GAME_NONE;
            }
            base += 1;
            slot = base & BYTE_MASK;
        } while (SEAM_EXPR(g_Battle.turn_count >= slot, g_Battle.turn_count > slot));
    }
}

/* func_800A0A04 */
MATCH void Battle_CastWardOfLight(void) {
    Battle_MarkDamageApplied();
    Battle_AddStatClamped(0xA, 4);
    Battle_RescaleStats(g_Battle.target);
}

/* Non-volatile view of the active battler index (0x80146374): battle_15.h
 * declares it volatile, whose byte load cannot feed the index arithmetic
 * without an extra mask. */

/* func_800A0A40 */
MATCH void Battle_CastTimedBlow(void) {
    volatile u16* battle_flags;
    u16           flag;
    u32           battler_index;

    battle_flags  = &g_Battle.flags;
    flag          = *battle_flags;
    battler_index = g_Battle.active_battler;
    *battle_flags = flag | BATTLE_STATE_DAMAGE_APPLIED;
    if (BATTLER_IS_PLAYER(battler_index)) {
        u16 base;

        /* FAKE: the destination slot is volatile: without it the scheduler sinks
         * the store past the volatile index reload and the load-delay `nop` the
         * original emits disappears. */
        base                                             = g_Game.members[battler_index].chr.hp;
        /* FAKE: volatile-drop keeps the original load and store order. */
        ((BattleTurn*)g_Battle.target_record)->hp_change = base - 1;
        BATTLE_ACTIVE_PARTY.chr.hp                       = 1;
    } else {
        u16 base;

        base                                             = ENEMY_COMBATANT(battler_index).hp;
        /* FAKE: volatile-drop keeps the original load and store order. */
        ((BattleTurn*)g_Battle.target_record)->hp_change = base - 1;
        ENEMY_COMBATANT(g_Battle.active_battler).hp      = 1;
    }
}

/* func_800A0B2C */
MATCH void Battle_CastSacrifice(void) {
    u8          battler;
    u16         base;
    BattleTurn* record;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        battler = LOBU(g_Battle.target);
        if (BATTLER_IS_PLAYER(battler)) {
            base = g_Game.members[battler].chr.hp;
        } else {
            base = ENEMY_COMBATANT(battler).hp;
        }
        if (base == 1u) {
            g_Battle.target_record->hp_change = 0;
            return;
        }
        record = *(BattleTurn**)&g_Battle.target_record;
        /* FAKE: volatile-drop cell read keeps the decrement ahead of the pointer
         * load, as the shipped code orders them. */
        ((BattleTurn*)record)->hp_change =
            SEAM_EXPR(base - 1, Seam_UnsignedToS16(Seam_SubSatU16(base == 0xFFFFu ? 0u : base, 1u)));
    }
}

/* func_800A0BF4 */
MATCH void Battle_CastCure(void) {
    ((BattleTurn*)g_Battle.target_record)->hp_change = Battle_CalcHeal(g_Battle.active_battler, g_Battle.target);
    Battle_CureStatus(g_Battle.target, STATUS_AILMENT_MASK);
}

/* Sets the panel task's unk_08 byte to 2 and its y half to -10. */
/* func_800A0C44 */
MATCH void Battle_CastTransfer(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -10;
}

/* sums the weighted affinity of each battle slot and stores the
 *           clamped result in the active record's halfword field.
 */
/* func_800A0C68 */
MATCH void Battle_CastSuperCombo(void) {
    /* FAKE: retail reserves 8 stack bytes that no statement uses. */
    FAKE_STACK_PADS(u8, 8);
    u8* p;
    u8* base;
    s32 total;
    FAKE_REG(u8, i, "s2");
    s32 weight;
    /* FAKE: pin the divided increment to retail v0. */
    FAKE_REG(s32, value, "v0");

    p     = (u8*)&g_Battle.super_combo_hits;
    i     = 0;
    total = 0;
    if (*p != 0) {
        base = p - 0x62;
        do {
            weight = 3;
            if (i < 7) {
                weight = g_BattleSuperComboWeights[i];
            }
            value = (Battle_CalcDamage(SEAM_EXPR(base[0], g_Battle.active_battler),
                                       SEAM_EXPR(base[0x20], g_Battle.target), BATTLE_ELEMENT_FROM_WEAPON) *
                     weight) /
                    10;
            total += value;
            i++;
        } while (i < SEAM_EXPR(base[0x62], g_Battle.super_combo_hits));
    }
    if (total >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999)) + 1) {
        total = HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    }
    if (total < -HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999))) {
        total = -HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999));
    }
    g_Battle.target_record->hp_change = total;
}

/* resolves the battler's base value, applies the shared damage
 * helper, subtracts the selected record's first halfword and clamps the result
 * at zero.
 */
/* FAKE: _nv weak views avoid the andi and hoist the loads out of the prologue. */
/* FAKE: a second symbol forces the separate %hi/%lo load retail has. */

/* func_800A0D64 */
MATCH void Battle_CastMagicBall(void) {
    s32         index;
    u8          base_value;
    u8          battler;
    BattleTurn* record;

    index      = g_Battle.action_id;
    /* kept: the volatile table read changes the retail register schedule. */
    base_value = ((Ability*)g_Abilities)[index].power;
    g_Battle.target_record->hp_change =
        Battle_RollActionDamage(g_BattleActiveBattler_nv, g_BattleTarget_nv, base_value, 0);
    /* FAKE: keeps the record store ahead of the selector read. */
    FAKE_ORDER_FENCE();
    battler = g_BattleTarget_nv;
    if (BATTLER_IS_PLAYER(battler)) {
        g_Battle.target_record->hp_change -= g_Game.members[battler].chr.stats.defense;
    } else {
        g_Battle.target_record->hp_change -= ENEMY_COMBATANT(battler).stats.defense;
    }
    record = g_Battle.target_record;
    CLAMP_MIN(record->hp_change, 0);
}

/* func_800A0E68 */
MATCH void Battle_CastBoneDance(void) {
    Battle_ApplyHalfDamageAnim(0x20);
}

/* A party actor's fatigue rises below 5 and the party stats are rebuilt; an enemy actor loses a tenth of its
 * encounter HP from its max HP. Then, unless the target resists, the HP change leaves the target at 1 HP.
 */
/* func_800A0EC4 */
MATCH void Battle_CastDisembowel(void) {
    Character* member_chr;
    s32        record_index;
    u8         i;
    Character* cell;
    u8         timer;
    u16        max_hp;
    u16        tenth;
    u16        value;

    if (g_Battle.active_battler < 3) {
        record_index = g_Game.members[g_Battle.active_battler].character_index;
        timer        = g_SaveData.characters[record_index].fatigue;
        if (timer < 5) {
            g_SaveData.characters[record_index].fatigue = timer + 1;
            g_Game.members[g_Battle.active_battler].chr.fatigue += 1;
        }
        Char_RebuildStats(&g_SaveData.characters[g_Game.members[g_Battle.active_battler].character_index]);
        for (i = 0; i < g_Battle.party_count; i++) {
            member_chr = &g_Game.members[i].chr;
            cell       = &g_SaveData.characters[g_Game.members[i].character_index];
            Battle_CopyEquipSlots(member_chr, cell);
            member_chr->base = cell->stats;
        }
        Battle_ApplyFormationStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            g_Game.members[i].chr.stats = g_Game.members[i].chr.base;
        }
        Battle_ResetPartyStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            Battle_RescaleStats(i);
        }
    } else {
        max_hp = ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp;
        if (max_hp != 0xFFFF) {
            tenth = ENCOUNTER_ENEMIES[ENEMY_COMBATANT(g_Battle.active_battler).type].hp / 10;
            if (tenth < max_hp) {
                ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp = max_hp - tenth;
                ENEMY_COMBATANT(g_Battle.active_battler).base.max_hp -=
                    ENCOUNTER_ENEMIES[ENEMY_COMBATANT(g_Battle.active_battler).type].hp / 10;
                if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp <
                    ENEMY_COMBATANT(g_Battle.active_battler).hp) {
                    ENEMY_COMBATANT(g_Battle.active_battler).hp = ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp;
                }
            }
        }
    }
    if (!(u8)Battle_PickAbility(g_Battle.active_battler, g_Battle.target)) {
        if (g_Battle.target < 3) {
            member_chr = &g_Game.members[g_Battle.target].chr;
            value      = member_chr->hp;
        } else {
            value = ENEMY_COMBATANT(g_Battle.target).hp;
        }
        g_Battle.target_record->hp_change =
            SEAM_EXPR(value - 1, Seam_UnsignedToS16(Seam_SubSatU16(value == 0xFFFFu ? 0u : value, 1u)));
    }
}

/* sets bit 0x8000 in the damage status row for the active battler.
 */
/* func_800A1414 */
MATCH void Battle_GrantReprisal(void) {
    u32 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.damage_flags.value |= BATTLER_DAMAGE_REPRISAL;
        return;
    }
    ENEMY_COMBATANT(battler).turn.damage_flags.value |= BATTLER_DAMAGE_REPRISAL;
}

/* sets the selection-suppress bit for the active battler and
 *           advances its pending-count byte while below two.
 */
/* func_800A14B4 */
MATCH void Battle_CastFocus(void) {
    volatile u8* p;
    u32          slot;
    u32          index;
    u32          count;
    u32          next;
    u32          enemy_index;

    Battle_MarkDamageApplied();
    p    = &g_Battle.active_battler;
    slot = LOBU(p[0]);
    if (BATTLER_IS_PLAYER(slot)) {
        g_Game.members[slot].u.turn.action_flags.volatile_value |= BATTLER_ACTION_POWER_BOOST;
        index = *p * sizeof(PartyMember);
        count = (&g_Game.members[0].focus_counter)[index];
        if (count < 2u) {
            next                                      = count + 1;
            (&g_Game.members[0].focus_counter)[index] = next;
        }
    } else {
        ENEMY_COMBATANT(slot).turn.action_flags.value |= BATTLER_ACTION_POWER_BOOST;
        enemy_index = *p - 3u;
        count       = g_BattleEnemyBattlers[enemy_index].focus_counter;
        if (count < 2u) {
            next                                             = count + 1;
            g_BattleEnemyBattlers[enemy_index].focus_counter = next;
        }
    }
}

/* sets flag bit 0x80 and increments the battler counter while below two.
 */
/* func_800A15DC */
MATCH void Battle_CastMeditation(void) {
    u32          player_index;
    s32          enemy_index;
    u8           counter;
    volatile u8* active_battler;
    u32          battler;

    Battle_MarkDamageApplied();
    active_battler = &g_Battle.active_battler;
    if ((battler = LOBU(*active_battler)) < 3U) {
        g_Game.members[battler].u.turn.action_flags.value |= BATTLER_ACTION_MEDITATION;
        player_index = *active_battler;
        counter      = g_Game.members[player_index].meditation_counter;
        if (counter < 2U) {
            g_Game.members[player_index].meditation_counter = counter + 1;
        }
    } else {
        ENEMY_COMBATANT(battler).turn.action_flags.value |= BATTLER_ACTION_MEDITATION;
        enemy_index = *active_battler - 3;
        counter     = g_BattleEnemyBattlers[enemy_index].meditation_counter;
        if (counter < 2U) {
            g_BattleEnemyBattlers[enemy_index].meditation_counter = counter + 1;
        }
    }
}

/* sets bit 0x100 in the damage status row for the active battler.
 */
/* func_800A1704 */
MATCH void Battle_GrantAlwaysHits(void) {
    u8 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.action_flags.value |= BATTLER_ACTION_ALWAYS_HITS;
        return;
    }
    ENEMY_COMBATANT(battler).turn.action_flags.value |= BATTLER_ACTION_ALWAYS_HITS;
}

/* gcc 2.7.2 treats a union member as an aggregate access, so the slot byte
 * is reloaded after each row store, as in retail. */
#define ACTIVE_BATTLER (((BattleTargetSelection*)&g_Battle.target)->sel)

/* clears the active battler's eight status bytes and its status flag bits, then
 * passes that battler to Battle_RescaleStats.
 */
/* func_800A17A4 */
MATCH void Battle_CastSanctuary(void) {
    u8 i;

    Battle_MarkDamageApplied();
    if (BATTLER_IS_PLAYER(ACTIVE_BATTLER)) {
        for (i = 0; i < 8; i++) {
            g_BattlePlayerDamageStatus[ACTIVE_BATTLER].pad_08[i] = 0;
        }
        g_Game.members[ACTIVE_BATTLER].u.turn.damage_flags.volatile_value &=
            ~(BATTLER_DAMAGE_REPRISAL | BATTLER_DAMAGE_IMMUNE);
        g_Game.members[ACTIVE_BATTLER].u.turn.action_flags.volatile_value &= 0xFFFBC43F;
        Battle_RescaleStats(ACTIVE_BATTLER);
    } else {
        for (i = 0; i < ENEMY_STAT_MULTIPLIER_COUNT; i++) {
            ENEMY_COMBATANT(ACTIVE_BATTLER).stat_multipliers[i] = 0;
        }
        ENEMY_COMBATANT(ACTIVE_BATTLER).turn.damage_flags.value &= ~(BATTLER_DAMAGE_REPRISAL | BATTLER_DAMAGE_IMMUNE);
        ENEMY_COMBATANT(ACTIVE_BATTLER).turn.action_flags.value &= 0xFFFBC43F;
        Battle_RescaleStats(ACTIVE_BATTLER);
    }
}

/* func_800A1978 */
MATCH void Battle_CastTornado(void) {
    u32 mode;
    u16 base;

    if RANDOM_MASK (1) {
        if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
            mode = g_Battle.target;
            if (mode < 3u) {
                base = g_Game.members[mode].chr.hp;
            } else {
                base = ENEMY_COMBATANT(mode).hp;
            }
            g_Battle.target_record->hp_change = base - 1;
        }
    }
}

/* sets bit 0x10000 in the damage status row for the active battler.
 */
/* func_800A1A30 */
MATCH void Battle_GrantDamageImmunity(void) {
    u32 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.damage_flags.value |= BATTLER_DAMAGE_IMMUNE;
        return;
    }
    ENEMY_COMBATANT(battler).turn.damage_flags.value |= BATTLER_DAMAGE_IMMUNE;
}

/* func_800A1AD0 */
MATCH void Battle_CastDepress(void) {
    u16 index;

    g_Battle.target_record->target_flags = 2;
    /* FAKE: the block keeps this statement in place; without it the match is 88.89%. */
    do {
        index = g_BattleActionId;
        ;
    } while (0);
    g_Battle.target_record->ap_change =
        Battle_RollActionDamage(g_BattleActiveBattler, *(u8*)(void*)&g_Battle.target, g_Abilities[index].power, 1);
}

/* func_800A1B38 */
MATCH void Battle_CastKyrie(void) {
    u8 battler;

    if (Battle_RollKyrieHit(g_Battle.active_battler, g_Battle.target) == 0) {
        battler = LOBU(g_Battle.target);
        if (BATTLER_IS_PLAYER(battler)) {
            g_Battle.target_record->hp_change = g_Game.members[battler].chr.hp;
        } else {
            g_Battle.target_record->hp_change = Seam_UnsignedToS16(ENEMY_COMBATANT(battler).hp);
        }
    }
}

/* func_800A1BE4 */
MATCH void Battle_CastFullHPBreath(void) {
    Battle_SelectionDelta(1);
}

/* INFERRED: the +0x00 flag word and 0x140-byte row match Battle_SelectStepRule. */

/* calls Battle_MarkDamageApplied. When the selection index is below 3, sets
 * flag 0x400 in each active player row and then clears it from the row
 * selected by the current selection index.
 */
/* func_800A1CB4 */
MATCH void Battle_CastMonopolize(void) {
    u8 slot;

    Battle_MarkDamageApplied();

    /* FAKE: retail reads g_Battle.party_count/target via BattleSelectionState; host reads g_Battle fields directly. */
    if (BATTLER_IS_PLAYER(FAKE(g_BattleSelectionState.selection_index) PORT(g_Battle.target))) {
        if (FAKE(g_BattleSelectionState.active_count) PORT(g_Battle.party_count) != 0u) {
            slot = 0;
            do {
                g_Game.members[slot].u.turn.action_flags.value |= BATTLER_ACTION_SELECT_EXCLUDED;
                slot++;
            } while (slot < FAKE(g_BattleSelectionState.active_count) PORT(g_Battle.party_count));
        }
        g_Game.members[g_Battle.target].u.turn.action_flags.value &= ~BATTLER_ACTION_SELECT_EXCLUDED;
    }
}

/* The target index selects one of three party members. */
#define BATTLE_ACTIVE_MEMBER_COUNT 3
/* Fatigue rises only below this value. */
#define BATTLE_TIMER_MAX           9

/* Raises the target member's fatigue below the cap, rebuilds its stats, then refreshes every member's equipment and
 * stat blocks and the formation bonuses before the target's max HP goes out as the HP change.
 */
/* func_800A1D84 */
MATCH void Battle_UseMandrake(void) {
    Character* member_chr;
    s32        record_index;
    u8         i;
    Character* cell;
    u8         timer;

    if (g_Battle.target < BATTLE_ACTIVE_MEMBER_COUNT) {
        record_index = g_Game.members[g_Battle.target].character_index;
        timer        = g_SaveData.characters[record_index].fatigue;
        if (timer < BATTLE_TIMER_MAX) {
            g_SaveData.characters[record_index].fatigue = timer + 1;
            g_Game.members[g_Battle.target].chr.fatigue += 1;
        }
        Char_RebuildStats(&g_SaveData.characters[g_Game.members[g_Battle.target].character_index]);
        for (i = 0; i < g_Battle.party_count; i++) {
            member_chr = &g_Game.members[i].chr;
            cell       = &g_SaveData.characters[g_Game.members[i].character_index];
            Battle_CopyEquipSlots(member_chr, cell);
            member_chr->base = cell->stats;
        }
        Battle_ApplyFormationStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            g_Game.members[i].chr.stats = g_Game.members[i].chr.base;
        }
        Battle_ResetPartyStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            Battle_RescaleStats(i);
        }
        member_chr = &g_Game.members[g_Battle.target].chr;
        g_Battle.target_record->hp_change =
            SEAM_EXPR(-(s16)member_chr->stats.max_hp, Seam_NegUnsignedToS16(member_chr->stats.max_hp));
    }
}

/* sets bit 0x1000 in the damage status row's +0x04 flag word for the
 * active battler, then forwards the selection state to Battle_RescaleStats.
 */
/* func_800A2120 */
MATCH void Battle_CastLastResort(void) {
    u32 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.action_flags.value |= BATTLER_ACTION_SELECTION_BONUS;
    } else {
        ENEMY_COMBATANT(battler).turn.action_flags.value |= BATTLER_ACTION_SELECTION_BONUS;
    }
    Battle_RescaleStats(g_Battle.target);
}

/* func_800A21D0 */
MATCH void Battle_CastGloom(void) {
    Battle_SetSelectionFlag(0x800u);
}

/* func_800A22CC */
MATCH void Battle_CastBerserk(void) {
    volatile u8* battler_index_cell;
    u32          battler_index;

    Battle_MarkDamageApplied();
    battler_index_cell = &g_Battle.active_battler;
    battler_index      = LOBU(*battler_index_cell);
    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.action_flags.volatile_value |= BATTLER_ACTION_CHARGING;
        g_Game.members[*battler_index_cell].charge_counter = 0;
    } else {
        ENEMY_COMBATANT(battler_index).turn.action_flags.value |= BATTLER_ACTION_CHARGING;
        ENEMY_COMBATANT(*battler_index_cell).berserk_counter = 0;
    }
    Battle_RescaleStats(g_Battle.target);
}

/* func_800A23CC */
MATCH void Battle_CastVenom(void) {
    Battle_MarkDamageApplied();
    Battle_TryAddStatus(STATUS_CONFUSED);
    Battle_TryAddStatus(STATUS_POISONED);
    Battle_TryAddStatus(STATUS_BLIND);
}

/* func_800A2404 */
MATCH void Battle_CastDeath(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_DEATH;
    Battle_InflictInstantDeath();
}

/* func_800A243C */
MATCH void Battle_CastDragonBreath(void) {
    Battle_SelectionDelta(2);
}

/* func_800A250C */
MATCH void Battle_InflictInkBlindness(void) {
    u8 battler_index;
    u8 selection_type;

    Battle_MarkDamageApplied();
    battler_index = g_BattleActiveBattler;
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        selection_type = g_BattleTarget;
    } while (0);
    if (Battle_RollElementHit(battler_index, selection_type, 0x80) == 0) {
        Battle_AddStatus(g_Battle.target, STATUS_BLIND);
    }
}

/* func_800A2560 */
MATCH void Battle_LeechPowerDrain(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_LEECH_POWER;
    Battle_DrainAP();
}

/* func_800A2598 */
MATCH void Battle_CastDemonbane(void) {
    BattleTurn* record;
    s32         slot;
    u8          mode;

    mode = LOBU(g_Battle.target);
    if (mode < 3u) {
        g_Battle.target_record->hp_change =
            Battle_CalcDamage(g_Battle.active_battler, mode, BATTLE_ELEMENT_FROM_WEAPON);
    } else {
        g_Battle.target_record->hp_change =
            Battle_CalcDamage(g_Battle.active_battler, mode, BATTLE_ELEMENT_FROM_WEAPON);
        slot = LOBU(g_Battle.target);
        slot -= 3;
        if (g_BattleEnemyBattlers[slot].enemy_id.byte.family == ENEMY_FAMILY_DEMON) {
            record = *(BattleTurn**)&g_Battle.target_record;
            record->hp_change *= 2;
        }
    }
}

/* func_800A2668 */
MATCH void Battle_CastParalyzer(void) {
    volatile u8* battler;
    u8           battler_index;
    u8           selection_type;
    s32          half;

    battler       = &g_BattleActiveBattler;
    battler_index = *battler;
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        selection_type = g_BattleTarget;
    } while (0);
    half = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON) / 2;
    g_Battle.target_record->hp_change = half;
    if (half != 0 && Battle_PickAbility(*battler, g_Battle.target) == 0) {
        Battle_TryAddStatus(STATUS_PARALYZED);
    }
}

/* clears the 0x40000 selection flag on every free slot's damage-status
 * row (player rows 0-2, enemy rows indexed by slot-3 up to 10), then sets the
 * same flag on the active battler's row.
 */
/* func_800A26F0 */
MATCH void Battle_CastNoting(void) {
    u8 slot;

    Battle_MarkDamageApplied();
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) == 0u) {
            PORT(if (HOOK_SELECT(g_Battle.target, HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? slot : g_Battle.target) <
                     BATTLE_PARTY_CHARACTERS_COUNT))
            g_Game.members[HOOK_SELECT(g_Battle.target, HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? slot : g_Battle.target)]
                .u.turn.action_flags.value &= ~BATTLER_ACTION_SELECTED;
        }
    }

    for (slot = 3u; slot < 11u; slot++) {
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) == 0u) {
            PORT(
                if (HOOK_SELECT(g_Battle.target, HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? slot : g_Battle.target) >=
                        3u &&
                    HOOK_SELECT(g_Battle.target, HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? slot : g_Battle.target) < 11u))
            ENEMY_COMBATANT(
                HOOK_SELECT(g_Battle.target, HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? slot : g_Battle.target))
                .turn.action_flags.value &= ~BATTLER_ACTION_SELECTED;
        }
    }

    if (HOOK_SELECT(LOBU(g_Battle.target), HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? LOBU(g_Battle.active_battler)
                                                                                 : LOBU(g_Battle.target)) < 3u) {
        g_Game
            .members[HOOK_SELECT(LOBU(g_Battle.target), HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT)
                                                            ? LOBU(g_Battle.active_battler)
                                                            : LOBU(g_Battle.target))]
            .u.turn.action_flags.value |= BATTLER_ACTION_SELECTED;
        return;
    }
    PORT(if (HOOK_SELECT(LOBU(g_Battle.target), HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT) ? LOBU(g_Battle.active_battler)
                                                                                      : LOBU(g_Battle.target)) < 11u))
    ENEMY_COMBATANT(HOOK_SELECT(LOBU(g_Battle.target), HOOK_FIX(HOOK_FIX_NOTING_TARGET_SLOT)
                                                           ? LOBU(g_Battle.active_battler)
                                                           : LOBU(g_Battle.target)))
        .turn.action_flags.value |= BATTLER_ACTION_SELECTED;
}

/* Merged from battle_damage_rules.c */
/* The damage rules: action damage, resistances, heals, and the status add and cure. */

static s16  Battle_GetElementDamage(u8 battler_index, u16 element_mask);
static bool Battle_LacksAccessory(s32 battler_index, s32 compare_value);
static u8   Battle_LacksHelmet(s32 battler_index, s32 compare_value);

/* scales an attack's base damage by the battle damage rate and
 * variance percents, applies the active element rule modifier, a random
 * damage roll percent, and halving/voiding status flags of the target
 * battler before returning the final s16 damage.
 */
/* func_800A2880 */
MATCH s16 Battle_RollActionDamage(u8 unused, u8 battler_index, u16 base_value, u8 element_flag) {
    u32 rate_scale;
    u32 rate_variance;
    s32 scale;
    s32 damage;
    s32 multiplier;
    s32 rule_mask;
    s16 element_mod;
    u32 roll;
    rate_scale = g_BattleCalcStats[1].intelligence;
    scale      = (rate_scale + 100) * 100;
    damage     = (base_value * scale) / 100u;

    rate_variance = g_BattleCalcStats[0].intelligence;
    multiplier    = PERCENT_FULL - (rate_variance / 5);
    if (multiplier < 50) {
        multiplier = 50;
    }
    damage    = (damage * multiplier) / 100u;
    rule_mask = g_AbilityTraits[g_Battle.action_id].mask & ELEM_ALL;
    if (rule_mask != 0) {
        if (element_flag != 0) {
            element_mod = Battle_GetElementDamage(battler_index, rule_mask);
        } else {
            element_mod = Battle_SumElementDamage(battler_index, rule_mask);
        }
        damage = (damage * element_mod) / PERCENT_FULL;
    }

    roll   = RANDOM_MASK(7);
    damage = (damage * g_BattleDamageRates[roll]) / 10000;

    if ((BATTLER_IS_PLAYER(g_Battle.target)) && (g_SaveData.party.formation == 2) && (damage > 0)) {
        damage -= damage >> 2;
    }

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (g_Game.members[battler_index].u.turn.action_flags.value & BATTLER_ACTION_DAMAGE_HALVED) {
            damage /= 2;
        }
        if (g_Game.members[battler_index].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    } else {
        if (g_BattleEnemyBattlers[battler_index - 3u].turn.action_flags.value & BATTLER_ACTION_DAMAGE_HALVED) {
            damage /= 2;
        }
        if (g_BattleEnemyBattlers[battler_index - 3u].turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    }

    return Seam_ClampS16(damage, -32767, 32767);
}

/* func_800A2AE0 */
MATCH s16 Battle_SumElementDamage(u8 battler_index, u16 element_mask) {
    s32 result = 0;
    u8  element_index;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_FIRE) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[0];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_FROST) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[1];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_ELECTRIC) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[2];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_EARTH) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[3];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_WIND) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[4];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
    } else {
        if (element_mask & ELEM_FIRE) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[0];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_FROST) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[1];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_ELECTRIC) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[2];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_EARTH) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[3];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_WIND) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[4];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
    }

    return result;
}

/* Battler element rows: the resistance byte at +0x00 (Battle_CalcHeal) is
 * followed by the element-slot bytes the 0x1C0 element mask selects. */

/* func_800A2D70 */
MATCH static s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask) {
    s32 value = 0;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementHitRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementHitRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementHitRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_DEATH]];
        }
    } else {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementHitRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementHitRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementHitRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_DEATH]];
        }
    }

    if ((element_mask & (ELEM_PSIONIC | ELEM_STATUS | ELEM_DEATH)) == 0) {
        value = 0xFFFF; /* no element selected: -1 once truncated to s16. */
    }
    return HOOK_VALUE(HOOK_ELEMENT_RESISTANCE, value, battler_index, element_mask);
}

/* Battler element rows: the resistance byte at +0x00 (Battle_CalcHeal) is
 * followed by the element-slot bytes the 0x1C0 element mask selects. */

/* func_800A2EF0 */
MATCH static s16 Battle_GetElementDamage(u8 battler_index, u16 element_mask) {
    s32 value = 0;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementDamageRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementDamageRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementDamageRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_DEATH]];
        }
    } else {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementDamageRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementDamageRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementDamageRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_DEATH]];
        }
    }
    return value;
}

/* Player flag rows (stride 0x140) and enemy flag rows (stride 0x118) hold the
 * byte read here at record offset 0. */

/* func_800A3060 */
MATCH static s16 Battle_GetRuleResistance(u8 battler_index, u16 rule_mask) {
    u8  index;
    s32 value;

    value = 0;
    if (BATTLER_IS_PLAYER(battler_index)) {
        if (rule_mask & 0x20u) {
            index = g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY];
            value = g_BattleHolyHitRates[index];
        }
    } else if (rule_mask & 0x20u) {
        index = ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_HOLY];
        value = g_BattleHolyHitRates[index];
    }
    return value;
}

/* Player flag rows (stride 0x140) and enemy flag rows (stride 0x118) hold the
 * battler's heal-resistance byte at record offset 0. */

/* Selection-type flag table: the power byte at +0 of each 0x14-byte record. */

/* func_800A30E8 */
MATCH s32 Battle_CalcHeal(u8 unused, u8 battler_index) {
    u8  power;
    u8  resistance;
    u32 rate;
    s32 scale;
    s32 damage;

    HOOK_FUNC(HOOK_FUNC_BATTLE_CALC_HEAL, s32, battler_index);
    rate   = g_BattleCalcStats[1].intelligence + 100;
    power  = g_Abilities[g_Battle.action_id].power;
    scale  = rate * 100;
    damage = (power * scale) / 100u;

    if (BATTLER_IS_PLAYER(battler_index)) {
        resistance = g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY];
    } else {
        resistance = ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_HOLY];
    }

    damage = (damage * g_BattleHealRates[resistance]) / 10000;
    damage = HOOK_VALUE(HOOK_HEAL_AMOUNT, damage, battler_index, g_Battle.action_id);
    return Seam_ClampS16(-damage, -32767, 32767);
}

/* Applies the status bits named by status_mask to one battler (players below 3,
 * enemies from 3): each bit is set in g_Battle.pending_status unless the battler already has
 * it or a blocking status, then the merged word is stored back and published. */
/* func_800A31E0 */
MATCH void Battle_AddStatus(u8 battler_index, u16 status_mask) {
    u16  status;
    u8   slot;
    u32  merged;
    u16* acc;

    status_mask = HOOK_VALUE(HOOK_STATUS, status_mask, battler_index);
    if (battler_index < 3) {
        status = g_Game.members[battler_index].chr.status;
    } else {
        status = ENEMY_COMBATANT(battler_index).status;
    }
    if ((status_mask & STATUS_POISONED) && !(status & STATUS_POISONED)) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_POISONED;
    }
    if ((status_mask & STATUS_UNK_0) && !(status & STATUS_UNK_0)) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_UNK_0;
    }
    if ((status_mask & STATUS_UNK_1) && !(status & STATUS_UNK_1)) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_UNK_1;
    }
    if (status_mask & STATUS_SLEEPING) {
        if (Battle_LacksAccessory(battler_index, 6) & BYTE_MASK) {
            if (!(status & (STATUS_EGG | STATUS_SLEEPING))) {
                Battle_CureStatus(battler_index, 0x38);
                acc = &g_Battle.pending_status;
                *acc |= STATUS_SLEEPING;
                Battle_RestoreQueuedItem(battler_index);
                Battle_CancelTurn(battler_index);
            }
        }
    }
    if ((status_mask & STATUS_CONFUSED) && (Battle_LacksAccessory(battler_index, 8) & BYTE_MASK) &&
        !(status & (STATUS_EGG | STATUS_SLEEPING | STATUS_CONFUSED | STATUS_PARALYZED))) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_CONFUSED;
        Battle_RestoreQueuedItem(battler_index);
        g_BattleEffects[battler_index].arg.sway = 0;
        if (battler_index < 3) {
            g_Game.members[battler_index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
            g_Game.members[battler_index].u.turn.damage_flags.volatile_value &= ~2;
            g_Game.members[battler_index].u.turn.action_flags.volatile_value &= ~4;
        } else {
            ENEMY_COMBATANT(battler_index).turn.command.type = BATTLE_COMMAND_EXAMINE;
            ENEMY_COMBATANT(battler_index).turn.damage_flags.value &= ~2;
        }
    }
    if ((status_mask & STATUS_BLIND) && (Battle_LacksAccessory(battler_index, 9) & BYTE_MASK) &&
        (Battle_LacksHelmet(battler_index, 0x2B) & BYTE_MASK) &&
        !(status & (STATUS_EGG | STATUS_BLIND | STATUS_PARALYZED))) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_BLIND;
    }
    if ((status_mask & STATUS_SILENCED) && !(status & (STATUS_EGG | STATUS_SILENCED | STATUS_PARALYZED))) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_SILENCED;
    }
    if ((status_mask & STATUS_PARALYZED) && !(status & (STATUS_EGG | STATUS_PARALYZED))) {
        Battle_CureStatus(battler_index, 0x38);
        acc = &g_Battle.pending_status;
        *acc |= STATUS_PARALYZED;
        Battle_RestoreQueuedItem(battler_index);
        Battle_CancelTurn(battler_index);
    }
    if ((status_mask & STATUS_EGG) && !(status & STATUS_EGG)) {
        Battle_CureStatus(battler_index, 0x7E);
        acc = &g_Battle.pending_status;
        *acc |= STATUS_EGG;
        Battle_RestoreQueuedItem(battler_index);
        Battle_CancelTurn(battler_index);
    }
    slot = battler_index;
    if (BATTLER_IS_PLAYER(slot)) {
        GFX_PaletteFreeFadeTarget(&g_Game.members[slot].header.flags);
        merged                          = g_Game.members[slot].chr.status;
        merged                          = merged | g_Battle.pending_status;
        g_Game.members[slot].chr.status = merged;
    } else {
        GFX_PaletteFreeFadeTarget(&ENEMY_COMBATANT(slot).header);
        merged                       = ENEMY_COMBATANT(slot).status | g_Battle.pending_status;
        ENEMY_COMBATANT(slot).status = merged;
    }
    Battle_StartStatusFade(merged);
}

/* @returns whether the bytes at offsets 0x86/0x87 of g_Game.current select
 * compare_value (masked); only checks when (battler_index & 0xFF) < 3.
 */
/* func_800A3638 */
MATCH static bool Battle_LacksAccessory(s32 battler_index, s32 compare_value) {
    volatile u8* entry;
    s32          compare_byte;

    compare_byte = compare_value & BYTE_MASK;
    if ((battler_index & BYTE_MASK) < 3U) {
        entry = HOOK_IMMUNITY_OWNER_PTR(g_Game.current, g_Game.members[battler_index & BYTE_MASK]);
        if (SEAM_EXPR(*(entry + 0x86), ((PartyMember*)entry)->chr.equip.accessories[0]) == compare_byte ||
            SEAM_EXPR(*(entry + 0x87), ((PartyMember*)entry)->chr.equip.accessories[1]) == compare_byte) {
            return false;
        }
    }
    return true;
}

/* func_800A3688 */
MATCH static s32 Battle_LacksArmor(s32 battler_index, s32 compare_value) {
    return SEAM_EXPR(Battle_CompareStatusByte(battler_index, compare_value, 0x85),
                     Seam_CompareEquipByte(battler_index, g_Game.current->chr.equip.armor, compare_value));
}

/* func_800A36BC */
MATCH static u8 Battle_LacksHelmet(s32 battler_index, s32 compare_value) {
    return SEAM_EXPR(Battle_CompareStatusByte(battler_index, compare_value, 0x84),
                     Seam_CompareEquipByte(battler_index, g_Game.current->chr.equip.helmet, compare_value));
}

/* Non-volatile scratchpad work cell (0x1F800044), read/saved/restored around
 * the update exactly as the loader expects. */

/* Applies the battler's status masks, updates shared defense values when the
 * magic-defense bit changes, and restores the active work pointer. */
/* func_800A36F0 */
MATCH u16 Battle_CureStatus(u8 battler_index, u16 status_mask) {
    u16  status;
    uptr saved_work;

    if (BATTLER_IS_PLAYER(battler_index)) {
        status = g_Game.members[battler_index].chr.status;
    } else {
        status = ENEMY_COMBATANT(battler_index).status;
    }

    if (status_mask & STATUS_KO) {
        status &= ~STATUS_KO;
    }
    if (status_mask & STATUS_POISONED) {
        status &= ~STATUS_POISONED;
    }
    if (status_mask & STATUS_UNK_0) {
        status &= ~STATUS_UNK_0;
    }
    if (status_mask & STATUS_UNK_1) {
        status &= ~STATUS_UNK_1;
    }
    if (status_mask & STATUS_PARALYZED) {
        status &= ~STATUS_PARALYZED;
    }
    if (status_mask & STATUS_SLEEPING) {
        status &= ~STATUS_SLEEPING;
    }
    if (status_mask & STATUS_BLIND) {
        status &= ~STATUS_BLIND;
    }
    if (status_mask & STATUS_SILENCED) {
        status &= ~STATUS_SILENCED;
    }
    if (status_mask & STATUS_EGG) {
        status &= ~STATUS_EGG;
    }

    if ((status_mask & STATUS_CONFUSED) && (status & STATUS_CONFUSED)) {
        u32 slot;

        status &= ~STATUS_CONFUSED;
        slot = battler_index;
        if (BATTLER_IS_PLAYER(battler_index)) {
            COORD3_COPY(g_Game.members[slot].pos, g_BattleEffects[slot].pos);
        } else {
            COORD3_COPY(ENEMY_COMBATANT(slot).pos, g_BattleEffects[slot].pos);
        }
    }

    if (BATTLER_IS_PLAYER(battler_index)) {
        volatile u8* battler;
        battler = (u8*)(&g_Game.members[battler_index]);
        GFX_PaletteFreeFadeTarget((void*)battler);
        saved_work                               = g_BattleWorkCell;
        g_Game.members[battler_index].chr.status = status;
        g_BattleWorkCell                         = (uptr)battler;
        Battle_StartStatusFade(g_Game.members[battler_index].chr.status);
    } else {
        volatile u8* battler;
        battler = (u8*)&ENEMY_COMBATANT(battler_index);
        GFX_PaletteFreeFadeTarget((void*)battler);
        saved_work                            = g_BattleWorkCell;
        ENEMY_COMBATANT(battler_index).status = status;
        g_BattleWorkCell                      = (uptr)battler;
        Battle_StartStatusFade(ENEMY_COMBATANT(battler_index).status);
    }

    g_BattleWorkCell = saved_work;
    return status;
}

/* Local weak bindings (same mechanism as symbols.c) so the diff link step
 * resolves the semantic names; they do not affect compilation. */

/* func_800A39B4 */
MATCH void Battle_AddStatClamped(s16 delta, u8 stat_index) {
    s8* record;
    s8  stat;
    s32 total;
    s8  clamped;

    /* FAKE: volatile-drop cell read. */
    record = (s8*)g_Battle.target_record + stat_index;
    stat   = record[0x14];
    HOOK_ADJUST_STAT_CHANGE_DELTA(delta, g_Battle.active_battler, g_Battle.target);
    total = stat + delta;
    if (total >= 51) {
        clamped = 0x32;
    } else if (total < -25) {
        clamped = -0x19;
    } else {
        clamped = (delta + stat);
    }
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        record[0x14] = clamped;
    } while (0);
}

/* func_800A3A10 */
MATCH u8 Battle_PickAbility(u8 battler_index, u8 selection_type) {
    return Battle_RollHitForSelection(selection_type, Battle_GetElementResistance);
}

/* func_800A3B6C */
MATCH u8 Battle_RollElementHit(u8 battler_index, u8 selection_type, u16 input_mask) {
    s32 rate;
    s32 threshold;
    s32 roll_seed;
    s16 temp;
    u8  ret;

    roll_seed = LOHU(g_BattleCalcStats[1].intelligence);
    threshold = (roll_seed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = LOHU(g_BattleCalcStats[0].intelligence);
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = Battle_GetElementResistance((selection_type & BYTE_MASK), (input_mask & ELEM_ALL));
    if (temp == -1) {
        ret = 0;
    } else {
        HOOK_STATUS_HIT_CHECK(ret, (threshold * rate * temp) / 10000, battler_index, selection_type);
    }
    return ret;
}

/* func_800A3C9C */
MATCH u8 Battle_RollKyrieHit(u8 battler_index, u8 selection_type) {
    return Battle_RollHitForSelection(selection_type, Battle_GetRuleResistance);
}

/* func_800A3DF8 */
MATCH u8 Battle_RollStatusHit(u8 battler_index, u8 selection_type) {
    s32 rate;
    s32 threshold;
    s32 roll_seed;
    s16 temp;
    u8  ret;

    roll_seed = LOHU(g_BattleCalcStats[1].intelligence);
    threshold = (roll_seed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = LOHU(g_BattleCalcStats[0].intelligence);
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = Battle_GetElementResistance((selection_type & BYTE_MASK), ELEM_STATUS);
    if (temp == -1) {
        ret = 0;
    } else {
        HOOK_STATUS_HIT_CHECK(ret, (threshold * rate * temp) / 10000, battler_index, selection_type);
    }
    return HOOK_VALUE(HOOK_STATUS_HIT, ret, battler_index, selection_type);
}

/* FAKE: LOBU reads the volatile g_Battle.target as a plain byte; the volatile load
 * would need an extra mask for the index arithmetic. */

/* sets the battler-dirty flag, then marks the active battler's
 * damage-status row present and clears its pending-select bit: player rows
 * below index 3, enemy rows above.
 */
/* func_800A3F28 */
MATCH void Battle_MarkDamageApplied(void) {
    u32           battler_index;
    volatile u16* battle_flags;
    u16           flag;

    battle_flags  = &g_Battle.flags;
    flag          = *battle_flags;
    battler_index = LOBU(g_Battle.target);
    *battle_flags = flag | BATTLE_STATE_DAMAGE_APPLIED;
    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.damage_flags.volatile_value |= BATTLER_DAMAGE_ROW_PRESENT;
        g_Game.members[g_Battle.target].u.turn.target_flags &= ~BATTLE_HIT_HP;
    } else {
        ENEMY_COMBATANT(battler_index).turn.damage_flags.volatile_value |= BATTLER_DAMAGE_ROW_PRESENT;
        ENEMY_COMBATANT(g_Battle.target).turn.target_flags &= ~0x1u;
    }
}

/* func_800A403C */
MATCH u8 Battle_ApplyStatChange(u8 stat_index) {
    u16 index;
    u8  saved;

    Battle_MarkDamageApplied();
    saved = stat_index;
    if (Battle_PickAbility(g_BattleActiveBattler, g_BattleTarget) != 0) {
        return 1;
    }
    index = g_BattleActionId;
    /* kept: the volatile table read changes the retail register schedule. */
    Battle_AddStatClamped((s8)((Ability*)g_Abilities)[index].power, saved);
    Battle_RescaleStats(g_Battle.target);
    return 0;
}

/* func_800A40D0 */
MATCH u8 Battle_AddAbilityStat(u8 stat_index) {
    u16 index;

    if (Battle_PickAbility(g_BattleActiveBattler, g_BattleTarget) != 0) {
        return true;
    }
    index = g_BattleActionId;
    /* kept: the volatile table read changes the retail register schedule. */
    Battle_AddStatClamped((s8)((Ability*)g_Abilities)[index].power, stat_index);
    Battle_RescaleStats(g_Battle.target);
    return false;
}

/* func_800A4160 */
MATCH static s32 Battle_AddStatDirect(s32 stat_index, s32 delta) {
    u8 type;

    type = stat_index;
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) != 0) {
        return 1;
    }
    Battle_AddStatClamped((s8)delta, type);
    Battle_RescaleStats(g_Battle.target);
    return 0;
}

/* func_800A41D8 */
MATCH u8 Battle_InflictStatus(s32 status_mask) {
    Battle_MarkDamageApplied();
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_AddStatus(g_Battle.target, status_mask);
        return 0;
    }
    return 1;
}

/* func_800A4238 */
MATCH u8 Battle_TryAddStatus(s32 status_mask) {
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_AddStatus(g_Battle.target, status_mask);
        return false;
    }
    return true;
}

/* func_800A4294 */
MATCH s16 Battle_RollHPDamage(s32 divisor) {
    u32 mode;
    u16 base;
    u16 type_mask;
    s32 mod;
    u16 element_mask;
    u32 battler;

    mode = g_Battle.active_battler;
    if (mode < 3u) {
        base = g_Game.members[mode].chr.hp;
    } else {
        base = ENEMY_COMBATANT(mode).hp;
    }
    type_mask    = g_AbilityTraits[g_Battle.action_id].mask;
    mod          = 100;
    element_mask = type_mask & ELEM_ALL;
    if ((type_mask & (ELEM_FIRE | ELEM_FROST | ELEM_ELECTRIC | ELEM_EARTH | ELEM_WIND)) != 0u) {
        mod = Battle_SumElementDamage(g_Battle.target, element_mask);
    }
    mod     = ((Seam_SafeDiv(base, divisor) * g_BattleDamageVariance[RANDOM_MASK(7)]) * mod) / 10000;
    battler = g_Battle.target;
    base    = BATTLER_IS_PLAYER(battler);
    if (base) {
        if (g_Game.members[battler].u.turn.damage_flags.volatile_value & BATTLER_DAMAGE_IMMUNE) {
            return 0;
        }
    } else {
        if (ENEMY_COMBATANT(battler).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            return 0;
        }
    }
    return Seam_ClampS16(mod, 0, 32767);
}

/* resets the stats of the first three battlers from the template at 0x801EBEF0: hit points
 * scaled down by fatigue, the other stats raised by the template, resistances copied.
 */
/* func_800A4458 */
MATCH void Battle_ResetPartyStats(void) {
    BattleStatDisplayTemplate* tpl;
    PartyMember*               work;
    u8                         slot;
    s16                        template_hp;
    s16                        max_hp;
    s16                        stat;
    u8                         res;

    slot = 0;
    tpl  = &g_BattleStatDisplayTemplate;

    do {
        if (g_Game.members[slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) {
            template_hp = tpl->max_hp;
            max_hp      = template_hp - ((template_hp * g_Game.members[slot].chr.fatigue + 5) / 10);
            work        = &g_Game.members[slot];

            work->chr.base.max_hp                 = max_hp;
            stat                                  = g_Game.members[slot].chr.base.power;
            g_Game.members[slot].chr.stats.max_hp = max_hp;

            stat                                 = stat + tpl->power;
            work->chr.base.power                 = stat;
            g_Game.members[slot].chr.stats.power = stat;

            stat                                   = g_Game.members[slot].chr.base.defense + tpl->defense;
            work->chr.base.defense                 = stat;
            g_Game.members[slot].chr.stats.defense = stat;

            stat                                   = g_Game.members[slot].chr.base.agility + tpl->agility;
            work->chr.base.agility                 = stat;
            g_Game.members[slot].chr.stats.agility = stat;

            stat                        = g_Game.members[slot].chr.base.intelligence + tpl->intelligence;
            work->chr.base.intelligence = stat;
            g_Game.members[slot].chr.stats.intelligence = stat;

            res                                           = tpl->resistances[0];
            work->chr.base.resistances[0]                 = res;
            g_Game.members[slot].chr.stats.resistances[0] = res;
            res                                           = tpl->resistances[1];
            work->chr.base.resistances[1]                 = res;
            g_Game.members[slot].chr.stats.resistances[1] = res;
            res                                           = tpl->resistances[2];
            work->chr.base.resistances[2]                 = res;
            g_Game.members[slot].chr.stats.resistances[2] = res;
            res                                           = tpl->resistances[3];
            work->chr.base.resistances[3]                 = res;
            g_Game.members[slot].chr.stats.resistances[3] = res;
            res                                           = tpl->resistances[4];
            work->chr.base.resistances[4]                 = res;
            g_Game.members[slot].chr.stats.resistances[4] = res;
            res                                           = tpl->resistances[5];
            work->chr.base.resistances[5]                 = res;
            g_Game.members[slot].chr.stats.resistances[5] = res;
            res                                           = tpl->resistances[6];
            work->chr.base.resistances[6]                 = res;
            g_Game.members[slot].chr.stats.resistances[6] = res;
            res                                           = tpl->resistances[7];
            work->chr.base.resistances[7]                 = res;
            g_Game.members[slot].chr.stats.resistances[7] = res;
            res                                           = tpl->resistances[8];
            work->chr.base.resistances[8]                 = res;
            g_Game.members[slot].chr.stats.resistances[8] = res;
        }
        slot++;
    } while (BATTLER_IS_PLAYER(slot));
}

/* D_800B492C */
u16 g_BattleDamageRates[BATTLE_DAMAGE_RATE_COUNT] = {0x0055, 0x005A, 0x005F, 0x0064, 0x0069, 0x006E, 0x0073, 0x0078,
                                                     0x012C, 0x00C8, 0x0064, 0x004B, 0x0032, 0x0019, 0x0000, 0xFF9C};
/* D_800B494C */
s16 g_BattleElementHitRates[BATTLE_RESISTANCE_RATE_COUNT]    = {0xFFFF, 0x0096, 0x0064, 0x004B,
                                                                0x0032, 0x0019, 0x0000, 0x0000};
/* D_800B495C */
s16 g_BattleElementDamageRates[BATTLE_RESISTANCE_RATE_COUNT] = {0x012C, 0x00C8, 0x0064, 0x004B,
                                                                0x0032, 0x0019, 0x0000, 0xFF9C};
/* D_800B496C */
s16 g_BattleHolyHitRates[BATTLE_RESISTANCE_RATE_COUNT]       = {0xFFFF, 0x00C8, 0x0064, 0x0032,
                                                                0x0019, 0x0000, 0x0000, 0x0000};
/* D_800B497C */
s16 g_BattleHealRates[BATTLE_RESISTANCE_RATE_COUNT] = {0xFED4, 0xFF38, 0xFF9C, 0x0000, 0x0032, 0x0064, 0x00C8, 0x0190};
/* D_800B498C */
s16 g_BattleDamageVariance[BATTLE_DAMAGE_VARIANCE_COUNT] = {0x0055, 0x005A, 0x005F, 0x0064,
                                                            0x0069, 0x006E, 0x0073, 0x0078};
