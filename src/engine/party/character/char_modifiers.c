#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Stores the value in the first empty slot of a byte table. */
/* func_801651DC */
MATCH s32 Char_AbilityAdd(s32 ability_id, s32 character_index, s32 to_stock, s32 mode) {
    u8* table;
    s32 limit;
    s32 index;
    s32 type;

    type = ability_id & BYTE_MASK;
    if (type == 0)
        return 0;
    if ((to_stock & BYTE_MASK) == 0) {
        limit = 10;
        table = Char_GetAbilities(character_index, type, mode);
    } else {
        limit = 128;
        table = g_SaveData.ability_stock;
    }
    index = 0;
    if ((limit & BYTE_MASK) != 0) {
        do {
            if (*table == 0) {
                *table = ability_id;
                return 1;
            }
            table++;
            index++;
        } while ((index & BYTE_MASK) < (u32)(limit & BYTE_MASK));
    }
    return 0;
}

/* func_80165280 */
MATCH bool Char_HPRestore(s32 character_index, s32 amount, s32 use_battle_copy) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((use_battle_copy & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->hp;
    if (current == rec->stats.max_hp) {
        return false;
    }
    rec->hp = (u16)(current + amount);
    limit   = rec->stats.max_hp;
    if (((u32)limit < (u32)((current + amount) & HALF_MASK)) || ((amount & HALF_MASK) == 0)) {
        rec->hp = (u16)limit;
    }
    if (rec->hp >= (u32)(rec->stats.max_hp >> 2)) {
        Char_ClearStatus(character_index & BYTE_MASK, STATUS_LOW_HP, use_battle_copy & BYTE_MASK);
    }
    return true;
}

/* Advances the record halfword toward its limit by delta, clamping at the limit. */
/* func_8016534C */
MATCH s32 Char_APRestore(s32 character_index, s32 amount, s32 use_battle_copy) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((use_battle_copy & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->ap;
    if (current == rec->stats.max_ap) {
        return 0;
    }
    rec->ap = (u16)(current + amount);
    limit   = rec->stats.max_ap;
    if (((u32)limit < (u32)((current + amount) & HALF_MASK)) || ((amount & HALF_MASK) == 0)) {
        rec->ap = limit;
    }
    return 1;
}

/* Advances the record byte toward its limit by delta, clamping upward at the limit, and restoring the limit when delta is empty. */
/* func_801653DC */
MATCH s32 Char_RestoreWillpower(s32 character_index, s32 amount, s32 mode) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((mode & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->willpower;
    if (current == rec->stats.willpower) {
        return 0;
    }
    rec->willpower = (u8)(current + amount);
    limit          = rec->stats.willpower;
    if (((u32)limit < (u32)((current + amount) & BYTE_MASK)) || ((amount & BYTE_MASK) == 0)) {
        rec->willpower = limit;
    }
    return 1;
}

/* The stat adds of a character: capped stat, willpower, stat, points, resistance and percent. */

/* Adds delta to *value unless already 999, clamps at 999. */
/* func_8016546C */
MATCH s32 Char_AddCappedStat(u16* value, s32 delta) {
    u16 current;
    u16 next;

    current = *value;
    HOOK_CAP_STAT_ADD(value, delta);
    if ((current & HALF_MASK) == HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7))) {
        return 0;
    }
    next   = (current + delta);
    *value = next;
    if ((next & HALF_MASK) >= HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U)) + 1) {
        *value = HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7));
    }
    return 1;
}

/* Adds delta to *value unless already 99, clamps at 99. delta is unsigned: a decrement is not representable in this path, so a negative delta would wrap to a large byte and clamp to 99. */
/* func_801654B0 */
MATCH s32 Char_AddWillpower(u8* value, u16 delta) {
    u8 current;
    u8 next;

    current = *value;
    if ((current & BYTE_MASK) == PERCENT_FULL - 1) {
        return 0;
    }
    next   = (current + delta);
    *value = next;
    if ((next & BYTE_MASK) >= (PERCENT_FULL + 0U)) {
        *value = PERCENT_FULL - 1;
    }
    return 1;
}

/* Moves the 16-bit record value toward its 999/0 bounds by delta, clamping at the crossed bound and returning the remaining distance. */
/* func_801654F4 */
MATCH s16 Char_AddStat(u16* value, s32 change) {
    u16 current;
    u16 next;
    s16 delta = change;

    current = *value;
    if (delta > 0) {
        HOOK_ADD_STAT_CAPPED(value, delta);
        if (current != HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7))) {
            next   = (current + delta);
            *value = next;
            if (next >= HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U)) + 1) {
                *value = HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7));
                return HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7)) - current;
            }
        }
        return 0;
    }
    if (delta < 0) {
        if (current != 0) {
            next   = (current + delta);
            *value = next;
            if ((s16)next >= 0) {
                return 0;
            }
            *value = 0;
            return -current;
        }
    }
    return 0;
}

/* Steps *value toward limit by delta, clamping upward at limit and downward at zero. */
/* func_80165570 */
MATCH s16 Char_AddPoints(u16* value, u16 limit, s16 delta) {
    u16 current;
    u16 next;

    current = *value;
    if (delta > 0) {
        if (current == limit)
            return 0;
        next   = (current + delta);
        *value = next;
        if (limit < next) {
            *value = limit;
            return (limit - current);
        }
        return delta;
    }
    if (delta < 0) {
        if (current == 0)
            return 0;
        next   = (current + delta);
        *value = next;
        if ((s16)next < 0) {
            *value = 0;
            return (0 - current);
        }
        return delta;
    }
    return 0;
}

/* Modifies a bounded byte counter by a signed delta: positive delta: increment counter, cap at 6 negative delta: decrement counter, floor at 0 zero delta:     set counter to 7 (special max) Returns 1 if the counter value changed, 0 otherwise. */
/* func_801655F4 */
MATCH s32 Char_AddResistance(u8* counter, s32 delta) {
    s32 signed_delta;

    signed_delta = (s8)delta;

    if (signed_delta > 0) {
        if (*counter >= 6) {
            return 0;
        }
        *counter = (*counter + delta);
        if (*counter >= 7) {
            *counter = 6;
        }
        return 1;
    }

    if (signed_delta < 0) {
        if (*counter >= 6) {
            return 0;
        }
        *counter = (*counter + delta);
        if ((s8)*counter < 0) {
            *counter = 0;
        }
        return 1;
    }

    if (*counter >= 7) {
        return 0;
    }
    *counter = 7;
    return 1;
}

/* Moves the 8-bit record value toward its 100/0 bounds by delta, clamping at the crossed bound; a value already at 100 stays put. */
/* func_80165694 */
MATCH u32 Char_AddPercent(u8* value, u8 delta) {
    u8 current;

    current = *value;
    if ((current & BYTE_MASK) == PERCENT_FULL) {
        return 0;
    }
    current = (current + delta);
    *value  = current;
    if ((s8)current < 0) {
        *value = 0;
    }
    if (*value < (PERCENT_FULL + 1U)) {
        return 1;
    }
    *value = PERCENT_FULL;
    return 1;
}

/* Clears mask bits in a record's status word, reading either the field records (0x80144968, stride 0xA4) or their battle copies (0x80145F04, stride 0x140). */
/* func_801656EC */
MATCH u32 Char_ClearStatus(u8 index, u16 mask, u8 mode) {
    Character* record;
    u16        status;
    Character* store;
    u8         i;

    i = index & BYTE_MASK;
    if ((mode & BYTE_MASK) == 0) {
        record = &g_SaveData.characters[i];
    } else {
        record = &g_Game.members[i].chr;
    }
    status = record->status;
    store  = record;
    if ((status & mask) != 0) {
        store->status = status & ~mask;
        return true;
    }
    return false;
}

/* Weapon weight reduces agility before weapon-specific bonuses apply. */
/* func_80165760 */
MATCH void Char_ApplyWeapon(Character* character) {
    Character* record;
    Stats*     stats;
    u8         type;

    record = character;
    type   = record->equip.weapon;
    Char_AddStat(&record->stats.power, g_Weapons[type].power);
    Char_AddStat(&record->stats.agility, -g_Weapons[type].weight);
    stats = &record->stats;
    switch (type - WEAPON_DEADLY_BLADE) {
        case 0:
            Char_AddPercent(&stats->critical_chance, 8);
            break;
        case WEAPON_SEEKING_SWORD - WEAPON_DEADLY_BLADE:
            Char_AddStat(&stats->defense, 5);
            Char_AddStat(&stats->agility, 5);
            Char_AddStat(&stats->intelligence, 5);
            break;
        case WEAPON_ASHURAS_SWORD - WEAPON_DEADLY_BLADE:
            Char_AddResistance(&stats->resistances[RES_INDEX_DEATH], 3);
            break;
        case WEAPON_MAGICIAN_ROD - WEAPON_DEADLY_BLADE:
            Char_AddStat(&stats->intelligence, 3);
            break;
        case WEAPON_BERYL_ROD - WEAPON_DEADLY_BLADE:
            Char_AddStat(&stats->intelligence, 5);
            break;
        case WEAPON_BLESSED_STAFF - WEAPON_DEADLY_BLADE:
            Char_AddResistance(&stats->resistances[RES_INDEX_DEATH], 1);
            break;
        case WEAPON_OUROBOROS - WEAPON_DEADLY_BLADE:
            Char_AddStat(&stats->intelligence, 0xA);
            Char_AddResistance(&stats->resistances[RES_INDEX_DEATH], 1);
            Char_AddResistance(&stats->resistances[RES_INDEX_STATUS], 1);
            break;
        case WEAPON_GUNGINIR - WEAPON_DEADLY_BLADE:
            Char_AddPercent(&stats->accuracy, 0xA);
            break;
        case WEAPON_THIEVES_KNIFE - WEAPON_DEADLY_BLADE:
            Char_AddPercent(&stats->surprise_chance, 5);
            Char_AddPercent(&stats->critical_chance, 4);
            break;
        case WEAPON_SLICER - WEAPON_DEADLY_BLADE:
            Char_AddPercent(&stats->critical_chance, 8);
            break;
        case WEAPON_LIFESTEALER - WEAPON_DEADLY_BLADE:
            Char_AddResistance(&stats->resistances[RES_INDEX_DEATH], 3);
            break;
        case WEAPON_HOMING_BOMB - WEAPON_DEADLY_BLADE:
            Char_AddPercent(&stats->accuracy, 0x1E);
            break;
    }
}
