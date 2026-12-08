/* The damage rules: hit rolls, base damage, defense, scaling and poison damage. */
#include "battle_03.h"

static u32 Battle_RollBaseDamage(u8 attacker_slot, u8 target_slot, u8 skip_reduction);
static u32 Battle_RollHitOnParty(s16 damage, u32 battler_index, u32 target_index);
static u32 Battle_RollHitOnEnemy(s16 damage, u8 attacker, u8 target);
static u32 Battle_CalcPartyDefense(void);
static u32 Battle_ScaleDamage(u32 unused, u8 battler_index, s32 damage_value);

/* func_801DBB78 */
MATCH u32 Battle_ApplyDamage(u8 attacker_slot, u8 target_slot) {
    s32 damage;

    if (BATTLER_IS_PLAYER(target_slot)) {
        g_Game.members[target_slot].u.turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
    } else {
        ENEMY_COMBATANT(target_slot).turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
    }
    damage = Battle_CalcDamage(attacker_slot, target_slot, BATTLE_ELEMENT_FROM_WEAPON);
    if (BATTLER_IS_PLAYER(target_slot)) {
        if (g_Game.members[target_slot].u.turn.damage_flags.value & BATTLER_DAMAGE_HURT_REACTION) {
            damage = g_Game.members[target_slot].chr.hp;
            Battle_QueueEvent(1, 0, 0, 30, D_801EB075);
            g_BattleMessageState = 1;
            g_Game.members[target_slot].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_HURT_REACTION;
        }
        if (damage > 0) {
            if (damage < g_Game.members[target_slot].chr.hp) {
                g_Game.members[target_slot].chr.hp -= damage;
            } else {
                if (damage - g_Game.members[target_slot].chr.hp < g_Game.members[target_slot].chr.willpower) {
                    if (!(g_Game.members[target_slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) &&
                        !(g_Game.members[target_slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                        g_Game.members[target_slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_WILLPOWER_SURVIVED;
                    }
                }
                g_Game.members[target_slot].chr.hp = 0;
            }
        } else if (g_Game.members[target_slot].chr.hp - damage < g_Game.members[target_slot].chr.stats.max_hp) {
            g_Game.members[target_slot].chr.hp -= damage;
        } else {
            g_Game.members[target_slot].chr.hp = g_Game.members[target_slot].chr.stats.max_hp;
            g_Game.members[target_slot].u.turn.target_flags |= BATTLE_HIT_HP_MAX;
        }
    } else if (ENEMY_COMBATANT(target_slot).hp != 65535) {
        if ((ENEMY_COMBATANT(target_slot).turn.damage_flags.value & BATTLER_DAMAGE_HURT_REACTION) &&
            ENEMY_COMBATANT(target_slot).hp <= 32767) {
            damage = ENEMY_COMBATANT(target_slot).hp;
            Battle_QueueEvent(1, 0, 0, 30, D_801EB075);
            g_BattleMessageState = 1;
            ENEMY_COMBATANT(target_slot).turn.damage_flags.value &= ~BATTLER_DAMAGE_HURT_REACTION;
        }
        if (damage > 0) {
            if (damage < ENEMY_COMBATANT(target_slot).hp) {
                ENEMY_COMBATANT(target_slot).hp -= damage;
            } else {
                ENEMY_COMBATANT(target_slot).hp = 0;
            }
        } else if (ENEMY_COMBATANT(target_slot).hp - damage < ENEMY_COMBATANT(target_slot).stats.max_hp) {
            ENEMY_COMBATANT(target_slot).hp -= damage;
        } else {
            ENEMY_COMBATANT(target_slot).hp = ENEMY_COMBATANT(target_slot).stats.max_hp;
            ENEMY_COMBATANT(target_slot).turn.target_flags |= BATTLE_HIT_HP_MAX;
        }
    }
    if (attacker_slot < 3 && g_Game.members[attacker_slot].character_index == 5 && damage != 0) {
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_SLEEP_SHELLS &&
            !func_800A3DF8(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_SLEEPING);
        }
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_FLASH_SHELLS &&
            !func_800A3DF8(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_BLIND);
        }
        if (g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_GAS_SHELLS &&
            !func_800A3DF8(attacker_slot, target_slot)) {
            Battle_AddStatus(target_slot, STATUS_CONFUSED);
        }
    }
    return (s16)damage;
}

/* computes one hit's damage: the element id defaults to the attacker's weapon,
 * then the weapon-vs-enemy-type doubling, status reactions, the random spread and the
 * +/-9999 clamp.
 */
/* func_801DC044 */
MATCH s16 Battle_CalcDamage(u8 attacker_slot, u8 target_slot, u16 element_id) {
    DamageSpread spread;
    s16          damage;
    u16          status;
    u8           flags;
    u16*         power;

    spread = g_BattleDamageSpread;
    if (element_id == BATTLE_ELEMENT_FROM_WEAPON) {
        if (BATTLER_IS_PLAYER(attacker_slot)) {
            g_ScratchPad.cells.halves[0] = g_Weapons[g_Game.members[attacker_slot].chr.equip.weapon].element;
        } else {
            g_ScratchPad.cells.halves[0] = 0;
        }
    } else {
        g_ScratchPad.cells.halves[0] = element_id;
    }
    if (BATTLER_IS_PLAYER(attacker_slot)) {
        if (g_Game.members[attacker_slot].u.turn.action_flags.value & BATTLER_ACTION_POWER_BOOST) {
            power = &g_BattleCalcStats[1].power;
            *power += (*power * g_Game.members[attacker_slot].focus_counter) >> 1;
            g_Game.members[attacker_slot].focus_counter = 0;
            g_Game.members[attacker_slot].u.turn.action_flags.value &= ~BATTLER_ACTION_POWER_BOOST;
        }
    } else if (ENEMY_COMBATANT(attacker_slot).turn.action_flags.value & BATTLER_ACTION_POWER_BOOST) {
        power                                        = &g_BattleCalcStats[1].power;
        *power                                       = (*power * ENEMY_COMBATANT(attacker_slot).focus_counter) >> 1;
        ENEMY_COMBATANT(attacker_slot).focus_counter = 0;
        ENEMY_COMBATANT(attacker_slot).turn.action_flags.value &= ~BATTLER_ACTION_POWER_BOOST;
    }
    damage = Battle_RollBaseDamage(attacker_slot, target_slot, 0);
    if (BATTLER_IS_PLAYER(attacker_slot) && !BATTLER_IS_PLAYER(target_slot)) {
        if ((g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DEMONSBANE ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_HOLY_AVENGER ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_ARIES_SPEAR) &&
            ENEMY_COMBATANT(target_slot).enemy_id.byte.family == ENEMY_FAMILY_DEMON) {
            damage *= 2;
        }
        if ((g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGON_BLADE ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGON_SPEAR ||
             g_Game.members[attacker_slot].chr.equip.weapon == WEAPON_DRAGONFANG) &&
            ENEMY_COMBATANT(target_slot).enemy_id.byte.family == ENEMY_FAMILY_DRAGON) {
            damage *= 2;
        }
    }
    if (BATTLER_IS_PLAYER(target_slot)) {
        status = g_Game.members[target_slot].chr.status;
        flags  = g_Game.members[target_slot].u.turn.damage_flags.value;
    } else {
        status = ENEMY_COMBATANT(target_slot).status;
        flags  = ENEMY_COMBATANT(target_slot).turn.damage_flags.value;
    }
    if (status & (STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING)) {
        if (status & STATUS_SLEEPING) {
            *(volatile s16*)&D_801463DA |= 0x40;
            if (BATTLER_IS_PLAYER(target_slot)) {
                Battle_CureStatus(g_Game.members[target_slot].slot, STATUS_SLEEPING);
                g_Game.members[target_slot].u.turn.counter = 0;
            } else {
                Battle_CureStatus(ENEMY_COMBATANT(target_slot).slot, STATUS_SLEEPING);
                ENEMY_COMBATANT(target_slot).turn.counter = 0;
            }
            if (damage == 0) {
                damage = 1;
            }
        }
        if (status & STATUS_CONFUSED) {
            *(volatile s16*)&D_801463DA |= 0x20;
            if (BATTLER_IS_PLAYER(target_slot)) {
                Battle_CureStatus(g_Game.members[target_slot].slot, STATUS_CONFUSED);
                g_Game.members[target_slot].u.turn.counter = 0;
            } else {
                Battle_CureStatus(ENEMY_COMBATANT(target_slot).slot, STATUS_CONFUSED);
                ENEMY_COMBATANT(target_slot).turn.counter = 0;
            }
            if (damage == 0) {
                damage = 1;
            }
        }
        if ((status & STATUS_PARALYZED) && damage == 0) {
            damage = 1;
        }
    } else if (BATTLER_IS_PLAYER(target_slot)) {
        damage = Battle_RollHitOnParty(damage, attacker_slot, target_slot);
    } else {
        damage = Battle_RollHitOnEnemy(damage, attacker_slot, target_slot);
    }
    if (flags & 0x2) {
        damage = (damage * spread.percent[RANDOM_MOD(8)]) / PERCENT_FULL;
    }
    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        damage = damage * 2 + (s16)Battle_RollBaseDamage(attacker_slot, target_slot, 1) / 4;
    }
    if (BATTLER_IS_PLAYER(target_slot) && g_SaveData.party.formation == 2) {
        damage -= damage >> 2;
    }
    if (status & STATUS_POISONED) {
        damage -= damage >> 2;
    }
    if ((status & (STATUS_CONFUSED | STATUS_SLEEPING)) && damage == 0) {
        damage = 1;
    }
    if ((g_Battle.flags & BATTLE_STATE_CRITICAL) && damage == 0) {
        damage = 1;
    }
    if (BATTLER_IS_PLAYER(target_slot)) {
        if (g_Game.members[target_slot].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    } else if (ENEMY_COMBATANT(target_slot).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
        damage = 0;
    }
    if (damage >= 10000) {
        damage = 9999;
    }
    CLAMP_MIN(damage, -9999);
    return damage;
}

/* Byte-displacement views over the local-work array (stride 0x140) and the
 * enemy-work array (stride 0x118). */

/* conditionally zeroes one local status bit after a random gate,
 * otherwise passing through the signed damage value unchanged.
 */
/* func_801DC73C */
MATCH static u32 Battle_RollHitOnParty(s16 damage, u32 battler_index, u32 target_index) {
    u16 flags;
    s32 threshold;
    u32 index;
    /* FAKE: enemy-index temp in v0; clean C leaves the v0/v1 tie-break
    * swapped (retail scales in v1, keeps the index in v0). */
    FAKE_REG(u32, enemy_index, "v0");

    index = target_index;
    if ((g_Battle.flags & BATTLE_STATE_CRITICAL) != 0u) {
        return (s32)damage;
    }

    battler_index &= BYTE_MASK;
    if (BATTLER_IS_PLAYER(battler_index)) {
        flags = g_Game.members[battler_index].chr.status;
    } else {
        goto enemy;
    }

have_flags:
    if ((flags & STATUS_BLIND) == 0u) {
        goto after_enemy;
    }
    if (RANDOM_MASK(2u) == 0u) {
        goto after_enemy;
    }
    goto clear;

enemy:
    enemy_index = battler_index - 3u;
    flags       = g_BattleEnemyBattlers[enemy_index].status;
    /* run the shared flag test */
    goto have_flags;

after_enemy:
    threshold = g_BattleCalcStats[0].evasion;
    if (threshold < RANDOM_PERCENT()) {
        /* threshold passed: clear the status instead */
        return (s32)damage;
    }

clear:
    g_Game.members[index & BYTE_MASK].u.turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
    return 0u;
}

/* lets the damage through, or blocks it and clears bit 0x10 of the target's flags,
 * by the attacker's status 0x8 roll, the target's 0x4 roll and the battler's accuracy roll.
 */
/* func_801DC894 */
MATCH static u32 Battle_RollHitOnEnemy(s16 damage, u8 attacker, u8 target) {
    u8 threshold;

    if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
        return damage;
    }
    if (BATTLER_IS_PLAYER(attacker)) {
        if (HAS_STATUS(g_Game.members[attacker], STATUS_BLIND) && RANDOM_MASK(2)) {
            ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            return 0;
        }
    } else if ((ENEMY_COMBATANT(attacker).status & STATUS_BLIND) && RANDOM_MASK(2)) {
        ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
        return 0;
    }
    if (attacker < 3 && (g_Game.members[attacker].u.turn.action_flags.value & BATTLER_ACTION_ALWAYS_HITS)) {
        return damage;
    }
    if ((ENEMY_COMBATANT(target).event_flags & ENEMY_EVENT_EVADE) && (RANDOM_MASK(2))) {
        ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
        return 0;
    }
    if (!BATTLER_IS_PLAYER(attacker)) {
        return damage;
    }
    threshold = g_BattleCalcStats[1].accuracy;
    if (RANDOM_PERCENT() < threshold) {
        return damage;
    }
    ENEMY_COMBATANT(target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
    return 0;
}

/* func_801DCAD8 */
MATCH static u32 Battle_RollBaseDamage(u8 attacker_slot, u8 target_slot, u8 skip_reduction) {
    s32 damage;
    s32 band;

    if (attacker_slot < PARTY_SLOT_COUNT) {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - g_BattleCalcStats[0].defense;
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        damage += RANDOM_MASK(1);
    } else if (target_slot < PARTY_SLOT_COUNT) {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - (Battle_CalcPartyDefense() & HALF_MASK);
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        band = damage / -5;
        if (damage >= -4)
            band = 0;
        if (damage < -0x33)
            band = 8;
        damage <<= 8;
        damage += (ENEMY_COMBATANT(attacker_slot).level << 8) * (((RANDOM_MOD(2)) + 2) << 8) /
                  (s_BattleDamageBandDivisors[band & BYTE_MASK] << 8);
        damage >>= 8;
        damage += RANDOM_MASK(1);
    } else {
        s32 base = g_BattleCalcStats[1].power;

        if (skip_reduction == 0)
            damage = base - g_BattleCalcStats[0].defense;
        else
            damage = base;
        if (damage < 0)
            damage = 0;
        damage += RANDOM_MASK(1);
    }
    return (s16)(Battle_ScaleDamage(attacker_slot, target_slot, damage));
}

/* func_801DCCB0 */
MATCH static u32 Battle_CalcPartyDefense(void) {
    u32 total;
    u32 i;
    u32 sum;
    u16 half;

    total = 0;
    i     = 0;
    if (g_Battle.party_count != 0u) {
        do {
            total += g_Game.members[i & BYTE_MASK].chr.stats.defense;
            i = i + 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    half = total;
    sum  = half / g_Battle.party_count;
    return (sum + g_BattleCalcStats[0].defense) >> 1u;
}

/* Record views: the scale-index byte sits at record offset 0xA4 of the local
 * work array (stride 0x140) and at record offset 0xB4 of the enemy work array
 * (stride 0x118). */

/* func_801DCD50 */
MATCH static u32 Battle_ScaleDamage(u32 unused, u8 battler_index, s32 damage_value) {
    s32  value;
    s32  damage;
    u32  slot;
    u16* scratch;
    /* FAKE: pins the first flag read to a1. */
    FAKE_REG(u16, flags, "a1");
    /* FAKE: pins the masked flag value to v0. */
    FAKE_REG(u16, mask, "v0");
    s16 element;

    damage = damage_value << 8;
    value  = (0x100 - ((damage / 0x3E800) << 17)) >> 8;
    CLAMP_MIN(value, 0xCD);
    scratch = (u16*)g_ScratchPad.cells.bytes;
    damage  = ((damage * value) >> 8) * D_801EAFA0[RANDOM_MASK(7u)] >> 8;
    flags   = *scratch;
    mask    = flags & 0x1Fu;
    if (mask != 0u) {
        element = func_800A2AE0(battler_index);
        damage  = (damage * element) / PERCENT_FULL;
    }
    if ((*scratch & 0x20u) != 0u) {
        if (BATTLER_IS_PLAYER(battler_index)) {
            damage = (damage * D_801EAFC0[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY]]) /
                     PERCENT_FULL;
        } else {
            slot = battler_index - 3u;
            damage =
                (damage * D_801EAFC0[g_BattleEnemyBattlers[slot].stats.resistances[RES_INDEX_HOLY]]) / PERCENT_FULL;
        }
    }

    if ((damage & BYTE_MASK) >= 0x80) {
        damage += 256;
    }
    return ((damage << 8) >> 16);
}

/* func_801DCEF8 */
MATCH void Battle_SetPoisonDamage(u32 battler_index) {
    s32 damage;

    battler_index &= BYTE_MASK;
    if (BATTLER_IS_PLAYER(battler_index)) {
        if (HAS_STATUS(g_Game.members[battler_index], STATUS_POISONED)) {
            damage                                         = (g_Game.members[battler_index].chr.hp + 5) / 10;
            g_Game.members[battler_index].u.turn.hp_change = damage;
        }
    } else {
        if ((ENEMY_COMBATANT(battler_index).status & STATUS_POISONED) != 0u) {
            damage                                        = (ENEMY_COMBATANT(battler_index).hp + 5) / 10;
            ENEMY_COMBATANT(battler_index).turn.hp_change = damage;
        }
    }
}

/* func_801DCFD0 */
MATCH static void Battle_CopyMembersToCharacters(void) {
    Cpy16* src;
    Cpy16* dest;
    Cpy16* end;
    u32    index;
    s32    member_offset;
    u8     party_slot;

    index = 0;
    if (g_Game.party_size != 0) {
        do {
            party_slot    = index & BYTE_MASK;
            member_offset = party_slot * BATTLE_PARTY_STRIDE;
            dest          = (Cpy16*)(&g_SaveData.characters[g_Game.members[party_slot].character_index]);
            src           = (Cpy16*)(D_80145F04 + member_offset);
            end           = (Cpy16*)(((u8*)src) + 0xA0u);
            do {
                *dest = *src;
                src += 1;
                dest += 1;
            } while (src != end);
            /* Copy the final word after the 0xA0-byte row sequence. */
            /* FAKE: the block holds this store in place; without it the match is 63.83%. */
            COPY_TAIL_WORD(dest, src);
            index += 1;
        } while (((index & BYTE_MASK)) < (g_PartySize));
    }
}

/* Byte-displacement views over the active-count byte, the local-work array
 * (stride 0x140) and the ability template records (stride 0xA4). */

/* func_801DD08C */
MATCH void Battle_CopyCharactersToMembers(void) {
    u8 index;

    index = 0u;
    while (index < g_Battle.party_count) {
        u32    work_offset;
        u8     template_index;
        Cpy16* src;
        Cpy16* dest;
        Cpy16* end;

        work_offset    = index * BATTLE_PARTY_STRIDE;
        template_index = g_Game.members[index].character_index;
        src            = (Cpy16*)(&g_SaveData.characters[template_index]);
        dest           = (Cpy16*)(g_Game.members[0].chr.name + work_offset);
        end            = src + 10;
        do {
            *dest = *src;
            src++;
            dest++;
        } while (src != end);
        *(u32*)dest = *(u32*)src;
        /* FAKE: FAKE_BARRIER holds the trailing-word copy before the increment;
         * without it the load-delay nop slot is filled by the increment. */
        FAKE_ORDER_FENCE(); /* FAKE: preserves the retail instruction order. */
        index++;
    }
}
