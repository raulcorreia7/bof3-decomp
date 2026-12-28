#include "battle_15.h"
#include "hooks/mods.h"
#include "shared/Effect_ShakeScreen.inc.c"
#include "platform/seams.h"

/* The result of a hit: the screen shake, the death touch, the damage flags and the damaged mark. */

/* Rolls the death touch of weapons 0x1B, 0x3F and 0x44: each unblocked target with death resistance under 6
 * gets damage flag 0x100 at 1 in 12; returns whether any target did. */
/* func_800A8F58 */
MATCH s32 Battle_RollDeathTouch(void) {
    s32 count;
    u8  i;
    s32 weapon;

    count  = 0;
    weapon = g_Game.current->chr.equip.weapon;
    if (weapon != WEAPON_DEATH_CLAWS) {
        if (weapon < 0x40) {
            if (weapon != WEAPON_HIDDEN_DAGGER) {
                return 0;
            }
        } else if (weapon != WEAPON_LIFESTEALER) {
            return 0;
        }
    }
    if (g_Battle.target_selector & BATTLE_TARGET_BOTH_SIDES) {
        if (g_Battle.target_selector & BATTLE_TARGET_PARTY_SIDE) {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                    if (g_Game.members[i].chr.stats.resistances[RES_INDEX_DEATH] < 6) {
                        if (RANDOM_MOD(12) == 0) {
                            count += 1;
                            g_Game.members[i].u.turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                        }
                    }
                }
            }
        } else {
            for (i = 3; i < 11; i++) {
                if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                    if (ENEMY_COMBATANT(i).stats.resistances[RES_INDEX_DEATH] < 6) {
                        if (RANDOM_MOD(12) == 0) {
                            count += 1;
                            ENEMY_COMBATANT(i).turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                        }
                    }
                }
            }
        }
        if ((u8)count != 0) {
            return 1;
        }
    } else if (g_Battle.target_selector < 3) {
        if (!(Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) &&
            (g_Game.members[g_Battle.target_selector].chr.stats.resistances[RES_INDEX_DEATH] < 6)) {
            if (RANDOM_MOD(12) == 0) {
                g_Game.members[g_Battle.target_selector].u.turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                return 1;
            }
        }
    } else {
        if (!(Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) &&
            (ENEMY_COMBATANT(g_Battle.target_selector).stats.resistances[RES_INDEX_DEATH] < 6)) {
            if (RANDOM_MOD(12) == 0) {
                ENEMY_COMBATANT(g_Battle.target_selector).turn.damage_flags.value |= BATTLER_DAMAGE_HURT_REACTION;
                return 1;
            }
        }
    }
    return 0;
}

/* Row field outside this target's include chain: the enemy action id halfword
 * at +0x74 of the 0x118-byte rows indexed by (slot - 3). */

/* Non-volatile alias for the selection-type byte at 0x80146375. Reading it
 * through the target's volatile g_Battle.action_type makes the compiler materialize
 * the zero-extension of every byte load (`andi rX,rX,0xFF`), which retail does
 * not carry; this distinct, non-volatile symbol keeps the retail `lbu` shape.
 * FAKE: non-volatile alias of g_Battle.action_type (same idiom as Battle_ActionHasElement).
 */

/* Non-volatile alias for the result byte at 0x80146384, used by the slot store
 * only. FAKE: the volatile store keeps retail's `li v0,1` out of the `bnez`
 * delay slot (pure C best 98.10%, scheduling at +0x168); the alias reaches
 * 100%.
 */

/* Enemy row view anchored at the status halfword (+0x82) of the 0x118-byte rows. */

/* Influence: while BATTLE_STATE_INFLUENCE is set and g_Battle.influence_target
 * is neither blocked nor the battler itself, a party member, or an enemy that is
 * confused, charging or below 2 intelligence, takes the Influence target: the
 * selector gets it and the function returns false. An enemy's all-target ability
 * takes its side mask and an ability without a target choice takes the enemy
 * itself; those, and every other case, return true and the caller picks the
 * target.
 */
/* func_800A9304 */
MATCH u8 Battle_CheckInfluenceTarget(u8 slot) {
    s32 index;
    u8  action;

    if (!(g_Battle.flags & BATTLE_STATE_INFLUENCE)) {
        return true;
    }
    if (Battle_SlotIsBlocked(g_Battle.influence_target)) {
        return true;
    }
    if (g_Battle.influence_target == slot) {
        return true;
    }
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        /* shared exit: the panel copies the current selection */
        goto copy_selection;
    }
    index = slot - BATTLE_PARTY_CHARACTERS_COUNT;
    if (g_BattleEnemyBattlers[index].stats.intelligence < 2 ||
        (g_BattleEnemyBattlers[index].status & STATUS_CONFUSED) ||
        (g_BattleEnemyBattlers[index].turn.action_flags.value & BATTLER_ACTION_CHARGING)) {
        if (g_Battle.action_type == BATTLE_ACTION_ABILITY) {
            action = g_Abilities[ENEMY_COMBATANT(slot).turn.command.id].targeting_flags;
            if (action & ABILITY_TARGET_FLAG_ALL) {
                if (!(action & ABILITY_TARGET_FLAG_BOTH_SIDES)) {
                    if (g_Battle.influence_target >= BATTLE_PARTY_CHARACTERS_COUNT) {
                        g_Battle.target_selector = BATTLE_TARGET_PARTY_SIDE;
                    } else {
                        g_Battle.target_selector = BATTLE_TARGET_ENEMY_SIDE;
                    }
                } else {
                    g_Battle.target_selector = BATTLE_TARGET_BOTH_SIDES;
                }
                return true;
            }
            if (!(action & ABILITY_TARGET_FLAG_SELECT)) {
                g_Battle.target_selector = slot;
                return true;
            }
        }
    } else {
        /* shared exit: the panel copies the current selection */
        return true;
    }

copy_selection:
    g_Battle.target_selector = g_Battle.influence_target;
    return false;
}

/* func_800A94A8 */
MATCH u8 Battle_PickRandomLivingSlot(void) {
    u8  choices[BATTLE_ENEMY_SLOT_COUNT];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            choices[count] = slot;
            count += 1u;
        }
    }

    Seam_OnZeroDivisor(count, return GAME_NONE);
    random_value = rand();

    return choices[random_value % count];
}

/* func_800A955C */
MATCH u8 Battle_PickRandomEnemySlot(void) {
    u8  choices[BATTLE_ENEMY_SLOT_COUNT];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 3u; slot < 11u; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            choices[count] = slot;
            count += 1u;
        }
    }

    Seam_OnZeroDivisor(count, return GAME_NONE);
    random_value = rand();

    return choices[random_value % count];
}

/* func_800A9610 */
MATCH void Battle_ApplyDamageFlags(u8 target_mask, u16 damage_flags) {
    s32 i;
    u8  slot;
    s32 battler_slot;
    s32 player_flags;
    s32 enemy_flags;

    if (target_mask & 0xC0) {
        if (target_mask & 0x80) {
            i            = 0;
            player_flags = damage_flags;
            do {
                slot = i & BYTE_MASK;
                if (!Battle_SlotIsBlocked(slot)) {
                    s32 member_offset;

                    member_offset                    = slot * sizeof(PartyMember);
                    g_PartyLeaderMode[member_offset] = 0xB;
                    g_Game.members[slot].u.turn.damage_flags.volatile_value |= player_flags;
                    Battle_SetSlotPending(slot);
                }
                i++;
            } while ((u32)(i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT);
        }
        if (target_mask & 0x40) {
            i           = BATTLE_PARTY_CHARACTERS_COUNT;
            enemy_flags = damage_flags;
            do {
                slot = i & BYTE_MASK;
                if (!Battle_SlotIsBlocked(slot)) {
                    ENEMY_COMBATANT(slot).header.mode = BATTLE_ENEMY_MODE_REACT;
                    ENEMY_COMBATANT(slot).turn.damage_flags.value |= enemy_flags;
                    Battle_SetSlotPending(slot);
                }
                i++;
            } while ((u32)(i & BYTE_MASK) < COMBATANT_COUNT);
        }
    } else {
        slot = target_mask & BYTE_MASK;
        if (!Battle_SlotIsBlocked(slot)) {
            if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
                s32 member_offset;

                battler_slot                     = slot;
                member_offset                    = battler_slot * sizeof(PartyMember);
                g_PartyLeaderMode[member_offset] = 0xB;
                g_Game.members[battler_slot].u.turn.damage_flags.volatile_value |= damage_flags;
                Battle_SetSlotPending(battler_slot);
            } else {
                battler_slot                              = slot;
                ENEMY_COMBATANT(battler_slot).header.mode = BATTLE_ENEMY_MODE_REACT;
                ENEMY_COMBATANT(battler_slot).turn.damage_flags.value |= damage_flags;
                Battle_SetSlotPending(battler_slot);
            }
        }
    }
}

/* marks battlers as damaged: bit 0x80 of the target_mask loops over
 * the three player rows, bit 0x40 over the eleven enemy rows, and a target_mask
 * without bits 0xC0 marks only the one indexed battler.
 */
/* func_800A9820 */
MATCH void Battle_MarkDamaged(u8 target_mask) {
    s32 i;
    u8  index;

    if (target_mask & 0xC0) {
        if (target_mask & 0x80) {
            for (i = 0; (u32)(i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                index = i & BYTE_MASK;
                if ((Battle_SlotIsBlocked(index) & BYTE_MASK) == 0) {
                    g_Game.members[index].u.turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
                }
            }
        }
        if (target_mask & 0x40) {
            for (i = 3; (u32)(i & BYTE_MASK) < COMBATANT_COUNT; i++) {
                index = i & BYTE_MASK;
                if ((Battle_SlotIsBlocked(index) & BYTE_MASK) == 0) {
                    ENEMY_COMBATANT(index).turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
                }
            }
        }
    } else {
        index = target_mask & BYTE_MASK;
        if (index < 3U) {
            g_Game.members[index].u.turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
            return;
        }
        ENEMY_COMBATANT(index).turn.damage_flags.value |= BATTLER_DAMAGE_TAKEN;
    }
}

/* scans the three local battler slots (0x140 stride) and enemy slots 3-10 (0x118 stride) for an entry with
 * its +0x00 flag and damage-status nibble 0xF0 both set; returns 1 if one exists, else 0.
 */
/* func_800A99AC */
MATCH s32 Battle_AnyDamagePending(void) {
    u8 i;

    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (ACTOR_IN_USE(g_Game.members[i]) &&
            (g_Game.members[i].u.turn.damage_flags.value & (BATTLER_DAMAGE_REACT_ANIM | BATTLER_DAMAGE_REACT_BLOCKED |
                                                            BATTLER_DAMAGE_TAKEN | BATTLER_DAMAGE_NUMBER)) != 0u) {
            return 1;
        }
    }

    for (i = 3; i < COMBATANT_COUNT; i++) {
        u32 index = (i - 3);

        if ((g_BattleEnemyBattlers[index].header.flags & 0x1u) != 0u &&
            (g_BattleEnemyBattlers[index].turn.damage_flags.value &
             (BATTLER_DAMAGE_REACT_ANIM | BATTLER_DAMAGE_REACT_BLOCKED | BATTLER_DAMAGE_TAKEN |
              BATTLER_DAMAGE_NUMBER)) != 0u) {
            return 1;
        }
    }

    return 0;
}

/* func_800A9A84 */
MATCH s32 Battle_CanUseAbilityOnTarget(void) {
    u32 id;

    id = g_Battle.action->ability_id;
    if (g_Abilities[id].targeting_flags & ABILITY_TARGET_FLAG_ALL) {
        return 0;
    }
    if (Battle_SlotIsBlocked(g_Battle.target_selector)) {
        if (id == 0x4C) {
            return 0;
        }
        if (id == 0x4D) {
            return 0;
        }
        if (id == 0xB4) {
            return 0;
        }
        return id != 0xB5;
    }
    if (id == 0x4C) {
        return 1;
    }
    if (id == 0x4D) {
        return 1;
    }
    if (id != 0xB4) {
        return id == 0xB5;
    }
    return 1;
}

/* func_800A9B44 */
MATCH s32 Battle_CanUseItemOnTarget(void) {
    u16 packed;
    u32 value;

    packed = g_Battle.action->ability_id;
    value  = packed;
    if ((Item_GetFlags(value >> 8, packed & BYTE_MASK) & ITEM_STORY_ITEM) != 0) {
        return 0;
    }
    if ((Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) != 0) {
        if (value == 0xE || value == 0x128) {
            return 0;
        }
        return 1;
    }
    if (value == 0xE) {
        return 1;
    }
    return value == 0x128;
}

/* Merged from battle_party_rescale.c */
/* The rescaling of party stats and panels, the learned abilities and the formation stats. */

static void Battle_RescalePanel(Character* rec, s32 slot);
static bool Battle_RollLearn(s32 slot);
static bool Battle_RollCantLearn(u8 slot);
static u32  Battle_HasLearnedAbility(u32 bit_index);
static bool Battle_SkillListFull(s32 battler_index);

/* Rescales one battler's stats: player slots defer to the player
 * stat routine; enemy slots scale their power, defense, agility and intelligence and their
 * reprisal, critical, evasion and accuracy from the base stats by the stat modifier bytes,
 * copy the resistances and apply the row's doubling and zeroing flags.
 */
/* func_800A9BD8 */
MATCH void Battle_RescaleStats(u8 slot) {
    HOOK_FUNC_VOID(HOOK_FUNC_BATTLE_RESCALE_STATS, slot);
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        Battle_RescalePanel(&g_Game.members[slot].chr, slot);
    } else {
        slot -= BATTLE_PARTY_CHARACTERS_COUNT;

        g_BattleEnemyBattlers[slot].stats.power = Battle_ScaleStat(
            g_BattleEnemyBattlers[slot].base.power, (g_BattleEnemyBattlers[slot].stat_multipliers[0] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.defense = Battle_ScaleStat(
            g_BattleEnemyBattlers[slot].base.defense, (g_BattleEnemyBattlers[slot].stat_multipliers[1] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.agility = Battle_ScaleStat(
            g_BattleEnemyBattlers[slot].base.agility, (g_BattleEnemyBattlers[slot].stat_multipliers[2] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.intelligence = Battle_ScaleStat(
            g_BattleEnemyBattlers[slot].base.intelligence, (g_BattleEnemyBattlers[slot].stat_multipliers[3] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.reprisal_chance =
            Battle_ScaleRate(g_BattleEnemyBattlers[slot].base.reprisal_chance,
                             (g_BattleEnemyBattlers[slot].stat_multipliers[4] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.critical_chance =
            Battle_ScaleRate(g_BattleEnemyBattlers[slot].base.critical_chance,
                             (g_BattleEnemyBattlers[slot].stat_multipliers[5] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.evasion = Battle_ScaleRate(
            g_BattleEnemyBattlers[slot].base.evasion, (g_BattleEnemyBattlers[slot].stat_multipliers[6] * 2) + 100);
        g_BattleEnemyBattlers[slot].stats.accuracy = Battle_ScaleRate(
            g_BattleEnemyBattlers[slot].base.accuracy, (g_BattleEnemyBattlers[slot].stat_multipliers[7] * 2) + 100);

        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_FIRE] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_FIRE];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_FROST] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_FROST];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_ELECTRIC] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_ELECTRIC];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_EARTH] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_EARTH];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_WIND] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_WIND];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_HOLY] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_HOLY];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_PSIONIC] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_PSIONIC];
        g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_DEATH] =
            g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_DEATH];

        if (g_BattleEnemyBattlers[slot].turn.action_flags.value & BATTLER_ACTION_CHARGING) {
            g_BattleEnemyBattlers[slot].stats.power = g_BattleEnemyBattlers[slot].stats.power * 3;
        }
        if (g_BattleEnemyBattlers[slot].turn.action_flags.value & BATTLER_ACTION_SELECTION_BONUS) {
            u16 total;
            u16 bonus;

            total                                     = g_BattleEnemyBattlers[slot].stats.power;
            bonus                                     = g_BattleEnemyBattlers[slot].stats.defense;
            g_BattleEnemyBattlers[slot].stats.defense = 0;
            g_BattleEnemyBattlers[slot].stats.power   = total + bonus;
        }
        g_BattleEnemyBattlers[slot].stats.power   = Battle_ScaleStat(g_BattleEnemyBattlers[slot].stats.power, 100);
        g_BattleEnemyBattlers[slot].stats.defense = Battle_ScaleStat(g_BattleEnemyBattlers[slot].stats.defense, 100);
        HOOK_RESCALE_ZERO_RESISTS_EARLY(g_BattleEnemyBattlers[slot]);
    }

    HOOK_RESCALE_ZERO_RESISTS_LATE(g_BattleEnemyBattlers[slot]);
}

/* Rescales the active battler's panel values: blends the four stat
 * quotes and the four element gauges toward their row tables, mirrors the
 * panel bytes and applies the element and status modifiers.
 */
/* func_800A9FC4 */
MATCH static void Battle_RescalePanel(Character* rec, s32 slot) {
    s32 party_slot;
    s32 member_slot;

    party_slot = slot & BYTE_MASK;

    rec->stats.power = Battle_ScaleStat(rec->base.power,
                                        ((s8)g_Game.members[party_slot].status.stat_multipliers[0] * 2) + PERCENT_FULL);
    rec->stats.defense = Battle_ScaleStat(
        rec->base.defense, ((s8)g_Game.members[party_slot].status.stat_multipliers[1] * 2) + PERCENT_FULL);
    rec->stats.agility = Battle_ScaleStat(
        rec->base.agility, ((s8)g_Game.members[party_slot].status.stat_multipliers[2] * 2) + PERCENT_FULL);
    rec->stats.intelligence = Battle_ScaleStat(
        rec->base.intelligence, ((s8)g_Game.members[party_slot].status.stat_multipliers[3] * 2) + PERCENT_FULL);
    rec->stats.reprisal_chance = Battle_ScaleRate(
        rec->base.reprisal_chance, ((s8)g_Game.members[party_slot].status.stat_multipliers[4] * 2) + PERCENT_FULL);
    rec->stats.critical_chance = Battle_ScaleRate(
        rec->base.critical_chance, ((s8)g_Game.members[party_slot].status.stat_multipliers[5] * 2) + PERCENT_FULL);
    rec->stats.evasion = Battle_ScaleRate(
        rec->base.evasion, ((s8)g_Game.members[party_slot].status.stat_multipliers[6] * 2) + PERCENT_FULL);
    rec->stats.accuracy = Battle_ScaleRate(
        rec->base.accuracy, ((s8)g_Game.members[party_slot].status.stat_multipliers[7] * 2) + PERCENT_FULL);

    rec->stats.resistances[0] = rec->base.resistances[0];
    rec->stats.resistances[1] = rec->base.resistances[1];
    rec->stats.resistances[2] = rec->base.resistances[2];
    rec->stats.resistances[3] = rec->base.resistances[3];
    rec->stats.resistances[4] = rec->base.resistances[4];
    rec->stats.resistances[5] = rec->base.resistances[5];
    rec->stats.resistances[6] = rec->base.resistances[6];
    rec->stats.resistances[8] = rec->base.resistances[8];

    if (g_Game.members[party_slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_DRAGON_FORM_QUEUED) {
        g_Game.members[party_slot].chr.stats.power = g_Game.members[party_slot].chr.stats.power * 3;
    }
    if (g_Game.members[party_slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_CHARGING) {
        g_Game.members[party_slot].chr.stats.power = g_Game.members[party_slot].chr.stats.power * 3;
    }
    if (g_Game.members[party_slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_SELECTION_BONUS) {
        u16 total;
        u16 bonus;

        total                                        = g_Game.members[party_slot].chr.stats.power;
        bonus                                        = g_Game.members[party_slot].chr.stats.defense;
        g_Game.members[party_slot].chr.stats.defense = 0;
        g_Game.members[party_slot].chr.stats.power   = total + bonus;
    }
    if (g_Game.members[party_slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_DRAGON_FORM) {
        if (g_Battle.dragon_form == 0x16) {
            g_Game.members[party_slot].chr.stats.evasion = g_Game.members[party_slot].chr.stats.evasion + 0x1E;
            g_Game.members[party_slot].chr.stats.critical_chance =
                g_Game.members[party_slot].chr.stats.critical_chance + 0x1E;
            g_Game.members[party_slot].chr.stats.evasion =
                Battle_ScaleRate(g_Game.members[party_slot].chr.stats.evasion, 100);
            g_Game.members[party_slot].chr.stats.critical_chance =
                Battle_ScaleRate(g_Game.members[party_slot].chr.stats.critical_chance, 100);
        }
    }

    member_slot = slot & BYTE_MASK;

    if (g_Game.members[member_slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_HOLY_RESIST_ZERO) {
        g_Game.members[member_slot].chr.stats.resistances[RES_INDEX_HOLY] = 0;
    }
    if (g_Game.members[member_slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_FIRE_RESIST_ZERO) {
        g_Game.members[member_slot].chr.stats.resistances[RES_INDEX_FIRE] = 0;
    }
    g_Game.members[member_slot].chr.stats.power = Battle_ScaleStat(g_Game.members[member_slot].chr.stats.power, 0x64);
    g_Game.members[member_slot].chr.stats.defense =
        Battle_ScaleStat(g_Game.members[member_slot].chr.stats.defense, 0x64);
}

/* The header mode byte the picked slot's work record carries. */
#define BATTLE_PICKED_SLOT_MODE 0xA

/* func_800AA368 */
MATCH s32 Battle_PickLearner(void) {
    u8            candidates[BATTLE_PARTY_CHARACTERS_COUNT];
    u8            count;
    u8            slot;
    u8            pick;
    u8            mask;
    u8            active;
    BattleAction* action;

    action = g_Battle.action;
    mask   = (u8)((g_AbilityTraits[action->ability_id].mask >> 9) & 1);
    active = g_Battle.target_selector;
    /* FAKE: keeps the count clear at the head of the branch (it fills the branch delay slot, not the load delay). */
    FAKE_ORDER_FENCE();
    count = 0;
    if (active & 0xC0) {
        for (slot = 0; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
            if (mask != 0) {
                if ((u8)Battle_RollLearn(slot) != 0) {
                    goto accept_multi_candidate;
                }
                goto next_multi_candidate;
            } else {
                if ((u8)Battle_RollCantLearn(slot) == 0) {
                    goto next_multi_candidate;
                }
            }
        accept_multi_candidate:
            candidates[count] = slot;
            count++;
        next_multi_candidate:;
        }
    } else {
        if (active < BATTLE_PARTY_CHARACTERS_COUNT) {
            if (mask != 0) {
                if ((u8)Battle_RollLearn(active) != 0) {
                    goto direct_selected;
                }
                goto collect_fallback;
            }
            if ((u8)Battle_RollCantLearn(active) == 0) {
                goto collect_fallback;
            }
        direct_selected:
            g_Game.members[g_Battle.target_selector].u.turn.damage_flags.volatile_value |= BATTLER_DAMAGE_LEARNING;
            g_Game.members[g_Battle.target_selector].header.mode = BATTLE_PICKED_SLOT_MODE;
            return 1;
        }
    collect_fallback:
        for (slot = 0; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
            if (mask != 0) {
                if ((u8)Battle_RollLearn(slot) != 0) {
                    goto accept_fallback_candidate;
                }
                goto next_fallback_candidate;
            } else {
                if ((u8)Battle_RollCantLearn(slot) == 0) {
                    goto next_fallback_candidate;
                }
            }
        accept_fallback_candidate:
            candidates[count] = slot;
            count++;
        next_fallback_candidate:;
        }
    }
    if (count == 0) {
        return 0;
    }
    pick                             = candidates[RANDOM_MOD(count)];
    g_Game.members[pick].header.mode = BATTLE_PICKED_SLOT_MODE;
    g_Game.members[pick].u.turn.damage_flags.volatile_value |= BATTLER_DAMAGE_LEARNING;
    return 1;
}

/* func_800AA5F4 */
MATCH static bool Battle_RollLearn(s32 slot) {
    slot &= BYTE_MASK;
    if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
        return 0;
    }
    if (!(g_Game.members[slot].u.turn.damage_flags.volatile_value & BATTLER_DAMAGE_EXAMINING)) {
        return 0;
    }
    if (g_Game.members[slot].u.turn.command.target != LOBU(g_Battle.active_battler)) {
        return 0;
    }
    if (Battle_HasLearnedAbility(LOBU(g_Battle.action->ability_id)) & BYTE_MASK) {
        return 0;
    }
    if (Battle_SkillListFull(slot) & BYTE_MASK) {
        return 0;
    }
    if (g_CharSlot[g_Game.members[slot].chr.character_id] != CHAR_INDEX_PECO) {
        slot = g_BattleLearnOdds[g_Abilities[g_Battle.action->ability_id].type >> 4];
    } else {
        slot = g_BattleLearnOddsPeco[g_Abilities[g_Battle.action->ability_id].type >> 4];
    }
    HOOK_LEARN_ROLL_CHECK(HOOK_VALUE(HOOK_LEARN_CHANCE, slot, g_Abilities[g_Battle.action->ability_id].type >> 4,
                                     g_Battle.action->ability_id));
}

/* For an ability that cannot be learned: the slot must be free, examining the
 * active battler (BATTLER_DAMAGE_EXAMINING, which only the Examine confirm
 * sets) and have a free skill row; then a one-in-two roll.
 */
/* func_800AA7A0 */
MATCH static bool Battle_RollCantLearn(u8 slot) {
    s32 random_range;
    u8  sub;

    if (Battle_SlotIsBlocked(slot) != 0) {
        return 0;
    }
    if ((g_Game.members[slot].u.turn.damage_flags.value & BATTLER_DAMAGE_EXAMINING) == 0) {
        return 0;
    }
    if (g_Game.members[slot].u.turn.command.target != g_Battle.active_battler) {
        return 0;
    }
    sub = Battle_SkillListFull(slot);
    if (sub == 0) {
        random_range = 2;
        return RANDOM_MOD(random_range) == 0;
    }
    return 0;
}

/* Whether the party has already learned the ability `bit_index` (its bit in g_LearnedAbilities). */
/* func_800AA874 */
MATCH static u32 Battle_HasLearnedAbility(u32 bit_index) {
    bit_index &= BYTE_MASK;
    return BIT_ARRAY_TEST(g_LearnedAbilities, bit_index) != 0;
}

/* func_800AA8A4 */
MATCH static bool Battle_SkillListFull(s32 battler_index) {
    s32 index;
    u8* row;

    index = 0;
    row   = g_Game.members[(battler_index & BYTE_MASK)].chr.abilities.skill;
    for (; (u32)(index & BYTE_MASK) < CHARACTER_ABILITY_COUNT; index++) {
        if (row[index & BYTE_MASK] == 0) {
            return false;
        }
    }
    return true;
}

/* The turn-end learn step: each free party slot marked BATTLER_DAMAGE_LEARNING
 * gets the active battler's ability when the party does not know it and its
 * ability flag 0x200 allows learning; the result tells Battle_TurnLearnTest
 * whether to show the learned or cannot-learn message. */
/* func_800AA8FC */
MATCH s32 Battle_LearnSkill(void) {
    s32 i;
    s32 off;
    s32 result;
    u32 flags;
    u16 type;
    u8  slot;

    HOOK_FUNC(HOOK_FUNC_BATTLE_LEARN_SKILL, s32);
    result = 0;
    for (i = 0; (i & BYTE_MASK) < 3U; i++) {
        slot = i;
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) == 0) {
            off   = slot * sizeof(PartyMember);
            flags = g_Game.members[slot].u.turn.damage_flags.value;
            if (flags & 0x8) {
                if ((Battle_HasLearnedAbility((u8)g_Battle.action->ability_id) & BYTE_MASK) == 0) {
                    type = g_Battle.action->ability_id;
                    if (g_AbilityTraits[type].mask & 0x200) {
                        Char_AbilityAdd(type, slot, 0, 1);
                        Char_AbilityAdd(g_Battle.action->ability_id, (&g_Game.members[0].character_index)[off], 0, 0);
                        type = g_Battle.action->ability_id;
                        BIT_ARRAY_SET(g_LearnedAbilities, type);
                        (void)HOOK_EVENT(HOOK_SKILL_LEARNED, g_Game.members[slot].character_index, type);
                    }
                    result = 1;
                }
            } else {
                g_Game.members[slot].u.turn.damage_flags.value = flags & ~8;
            }
        }
    }
    return result;
}

/* Absolute-address globals referenced only here. Left undefined in this
 * translation unit so address math lowers to %hi/%lo relocation pairs like
 * the original object code; definitions resolve via the module symbol list. */

/* Party formation shared with the camera task; 1=attack, 2=defense, 3=chain,
 * 4=magic. Read once per selection-phase tick (see Battle_RollActionDamage.c). */

/* applies the formation's stat changes to the party during the selection phase.
 * Char_AddStat moves a 0..999 stat by a delta; by formation (1=attack, 2=defense, 3=chain, 4=magic) the
 * base power, defence, reprisal chance, agility or intelligence of the party rows is eased.
 */
/* func_800AAA74 */
MATCH void Battle_ApplyFormationStats(void) {
    u16 value;
    u16 copy;
    u8  slot;

    switch (g_SaveData.party.formation) {
        case PARTY_FORMATION_ATTACK:
            Char_AddStat(&g_Game.members[0].chr.base.power, (g_Game.members[0].chr.base.power >> 1u));
            Char_AddStat(&g_Game.members[0].chr.base.defense, -((g_Game.members[0].chr.base.defense >> 2u)));
            Char_AddPercent(&g_Game.members[0].chr.base.reprisal_chance, g_Game.members[0].chr.base.reprisal_chance);
            return;
        case PARTY_FORMATION_DEFENSE:
            if (g_Battle.party_count != 0u) {
                slot = 0u;
                do {
                    if (Battle_SlotIsBlocked(slot) == 0u) {
                        Char_AddStat(&g_Game.members[slot].chr.base.agility,
                                     -((g_Game.members[slot].chr.base.agility >> 2u)));
                    }
                    slot += 1u;
                } while (slot < g_Battle.party_count);
            }
            return;
        case PARTY_FORMATION_CHAIN:
            if (g_Battle.party_count != 0u) {
                slot = 0u;
                do {
                    if (Battle_SlotIsBlocked(slot) == 0u) {
                        value                                 = g_Game.members[slot].chr.base.defense;
                        copy                                  = g_Game.members[0].chr.base.agility;
                        /* plain store: this driver owns the stat; only readers on the
                         * camera side need volatile ordering */
                        g_Game.members[slot].chr.base.agility = copy;
                        Char_AddStat(&g_Game.members[slot].chr.base.defense, -((value >> 1u)));
                    }
                    slot += 1u;
                } while (slot < g_Battle.party_count);
            }
            break;
        case PARTY_FORMATION_MAGIC:
            Char_AddStat(&g_Game.members[2].chr.base.intelligence, (g_Game.members[2].chr.base.intelligence >> 1u));
            Char_AddStat(&g_Game.members[0].chr.base.intelligence, -((g_Game.members[0].chr.base.intelligence >> 2u)));
            Char_AddStat(&g_Game.members[1].chr.base.intelligence, -((g_Game.members[1].chr.base.intelligence >> 2u)));
            break;
    }
}

/* Local weak bindings (same mechanism as symbols.c) so the diff link step
 * resolves these addresses; they do not affect compilation. */
