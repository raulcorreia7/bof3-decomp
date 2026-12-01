/* The enemy roster: adding, finding and clearing enemies, actor entries and panels. */
#include "battle_15.h"

static PartyMember* Battle_FindActorEntry(u8 entry_id);

void Battle_AddEnemy(s32 entry_index, s32 enemy_index, s32 entry_value);

MATCH void Battle_LoadEncounterEnemies(void) {
    u8* entries;
    u8  value;
    s32 slot;
    s32 count;

    g_Battle.enemy_count = 0;
    entries              = (u8*)(0x800E4000u + D_801CD78E[g_Battle.encounter * 4u] * 9u);
    slot                 = 0;
    count                = 0;

    do {
        value = entries[slot & BYTE_MASK];
        if (value != 0xFFu) {
            (void)Battle_AddEnemy(slot & BYTE_MASK, count & BYTE_MASK, value);
            count++;
        }
        slot++;
    } while ((slot & BYTE_MASK) < 8u);

    g_Battle.living_enemy_count = g_Battle.enemy_count;
}

/* Copies an encounter entry's work record into an enemy slot, resets the slot's task state and loads the enemy. */
MATCH static void Battle_AddEnemy(s32 encounter_index, s32 enemy_slot, s32 enemy_id) {
    volatile u8*  source;
    EnemyBattler* enemy;

    source = (volatile u8*)Battle_FindActorEntry(encounter_index);
    if (source != NULL) {
        enemy                    = &g_BattleEnemyBattlers[(u8)enemy_slot];
        *(BattleWorkImage*)enemy = *(BattleWorkImage*)source;
        SELF_SET(&g_BattleEnemyBattlers[(u8)enemy_slot]);
        SELF(EnemyBattler)->header.mode = 0;
        SELF(EnemyBattler)->header.step = SELF(EnemyBattler)->unk_03 = SELF(EnemyBattler)->unk_04 = 0;
        SELF(EnemyBattler)->unk_29                                                                = 4;
        SELF(EnemyBattler)->slot                                                                  = enemy_slot + 3;
        SELF(EnemyBattler)->unk_18 = SELF(EnemyBattler)->unk_1C = SELF(EnemyBattler)->unk_20 = SELF(EnemyBattler)->unk_0C = SELF(EnemyBattler)->unk_10 = SELF(EnemyBattler)->unk_14 =
            SELF(EnemyBattler)->unk_5D = SELF(EnemyBattler)->unk_5E = SELF(EnemyBattler)->unk_5F = 0;
        SELF(EnemyBattler)->unk_5C                                                               = 0;
        SELF(EnemyBattler)->unk_06                                                               = 0;
        SELF(EnemyBattler)->unk_07                                                               = 0;
        SELF(EnemyBattler)->unk_2B                                                               = 0;
        SELF(EnemyBattler)->unk_08                                                               = g_Battle.scroll_dir ^ 2;
        SELF(EnemyBattler)->unk_48                                                               = 0;
        Battle_LoadEnemyBattler(enemy_slot, enemy_id);
        Battle_SetEnemyPanelOffset((u8)enemy_slot, (u8)enemy_id);
        g_BattleEnemyBattlers[(u8)enemy_slot].unk_7F = 0;
        *source |= 0x40;
        g_Battle.enemy_count++;
    }
}

/* Copies an area enemy record into an enemy battler and clears its turn state. */
/* func_800AC218 */
MATCH void Battle_LoadEnemyBattler(u8 slot, u8 enemy_index) {
    u8 i;

    for (i = 0; i < ENEMY_NAME_LENGTH; i++) {
        g_BattleEnemyBattlers[slot].name[i] = ENCOUNTER_ENEMIES[enemy_index].name[i];
    }

    g_BattleEnemyBattlers[slot].enemy_id.byte.type   = ENCOUNTER_ENEMIES[enemy_index].enemy_id.byte.type;
    g_BattleEnemyBattlers[slot].enemy_id.byte.family = ENCOUNTER_ENEMIES[enemy_index].enemy_id.byte.family;
    g_BattleEnemyBattlers[slot].choice_ai            = ENCOUNTER_ENEMIES[enemy_index].choice_ai;
    g_BattleEnemyBattlers[slot].event_flags          = ENCOUNTER_ENEMIES[enemy_index].event_flags;
    g_BattleEnemyBattlers[slot].zenny                = ENCOUNTER_ENEMIES[enemy_index].zenny;
    g_BattleEnemyBattlers[slot].exp                  = ENCOUNTER_ENEMIES[enemy_index].exp;
    g_BattleEnemyBattlers[slot].level                = ENCOUNTER_ENEMIES[enemy_index].level;

    for (i = 0; i < ENEMY_SKILL_COUNT; i++) {
        g_BattleEnemyBattlers[slot].skills[i] = ENCOUNTER_ENEMIES[enemy_index].initial_skills[i];
    }

    g_BattleEnemyBattlers[slot].status   = ENCOUNTER_ENEMIES[enemy_index].status;
    g_BattleEnemyBattlers[slot].drops[0] = ENCOUNTER_ENEMIES[enemy_index].drops[0];
    g_BattleEnemyBattlers[slot].drops[1] = ENCOUNTER_ENEMIES[enemy_index].drops[1];

    g_BattleEnemyBattlers[slot].hp = g_BattleEnemyBattlers[slot].base.max_hp = ENCOUNTER_ENEMIES[enemy_index].hp;
    g_BattleEnemyBattlers[slot].ap = g_BattleEnemyBattlers[slot].base.max_ap = ENCOUNTER_ENEMIES[enemy_index].ap;
    g_BattleEnemyBattlers[slot].base.power                                   = ENCOUNTER_ENEMIES[enemy_index].power;
    g_BattleEnemyBattlers[slot].base.defense                                 = ENCOUNTER_ENEMIES[enemy_index].defense;
    g_BattleEnemyBattlers[slot].base.agility                                 = ENCOUNTER_ENEMIES[enemy_index].agility;
    g_BattleEnemyBattlers[slot].base.intelligence                            = ENCOUNTER_ENEMIES[enemy_index].intelligence;
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_FIRE]             = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_FIRE];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_FROST]            = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_FROST];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_ELECTRIC]         = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_ELECTRIC];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_EARTH]            = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_EARTH];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_WIND]             = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_WIND];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_HOLY]             = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_HOLY];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_PSIONIC]          = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_PSIONIC];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_STATUS]           = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_STATUS];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_DEATH]            = ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_DEATH];
    g_BattleEnemyBattlers[slot].stats                                        = g_BattleEnemyBattlers[slot].base;

    g_BattleEnemyBattlers[slot].unk_F0                  = ENCOUNTER_ENEMIES[enemy_index].unk_84[0];
    g_BattleEnemyBattlers[slot].unk_F1                  = ENCOUNTER_ENEMIES[enemy_index].unk_84[1];
    g_BattleEnemyBattlers[slot].type                    = enemy_index;
    g_BattleEnemyBattlers[slot].turn.counter            = 0;
    g_BattleEnemyBattlers[slot].turn.damage_flags.value = g_BattleEnemyBattlers[slot].turn.action_flags.value = 0;
    g_BattleEnemyBattlers[slot].unk_112                                                                       = 0;
    g_BattleEnemyBattlers[slot].unk_113                                                                       = 0;
    g_BattleEnemyBattlers[slot].unk_114                                                                       = 0;
    g_BattleEnemyBattlers[slot].unk_115                                                                       = 0;
    for (i = 0; i < ENEMY_STAT_MULTIPLIER_COUNT; i++) {
        g_BattleEnemyBattlers[slot].stat_multipliers[i] = 0;
    }
}

/* func_800AC704 */
MATCH s32 Battle_FindEnemySlotById(s32 enemy_id) {
    s32 index;
    s32 offset;

    index = 0;
    while ((index & BYTE_MASK) < 8U) {
        offset = (index & BYTE_MASK) * 136;
        if (MEM_PTR(u8, 0x800E4050u)[offset] == (enemy_id & BYTE_MASK)) {
            return index & BYTE_MASK;
        }
        index++;
    }
    return 255;
}

/* func_800AC754 */
MATCH static PartyMember* Battle_FindActorEntry(u8 entry_id) {
    s32 index;
    s32 offset;

    for (index = 0; (u32)(index & BYTE_MASK) < BATTLE_ENTRY_COUNT; index++) {
        offset = (index & BYTE_MASK) * BATTLE_ENTRY_STRIDE;
        if (g_Actors[index & BYTE_MASK].work[3] == BATTLE_ENTRY_TYPE && g_Actors[index & BYTE_MASK].fish_row == entry_id) {
            /* FAKE: retail reads g_Actors as volatile u8[]. */
            return (PartyMember*)(((volatile u8*)g_Actors) + offset);
        }
    }
    return NULL;
}

/* func_800AC7D0 */
MATCH s32 Battle_FindActorByEntry(s32 entry_id) {
    s32 index;
    s32 offset;

    index = 0;
    while ((u32)(index & BYTE_MASK) < BATTLE_ENTRY_COUNT) {
        offset = (index & BYTE_MASK) * BATTLE_ENTRY_STRIDE;
        if (g_Actors[index & BYTE_MASK].work[3] == BATTLE_ENTRY_TYPE && g_Actors[index & BYTE_MASK].fish_row == (entry_id & BYTE_MASK)) {
            return index & BYTE_MASK;
        }
        index++;
    }
    return 0xFF;
}

/* func_800AC844 */
MATCH void Battle_ShowActorEntry(u8 entry_id) {
    u8* entry = (u8*)Battle_FindActorEntry(entry_id);
    *entry &= ~ACTOR_FLAG_HIDDEN;
}

/* func_800AC870 */
MATCH void Battle_CopyActorEntry(s32 entry_id, PartyMember* source_record, s32 mode) {
    PartyMember* dest;

    dest = Battle_FindActorEntry(entry_id & BYTE_MASK);
    switch (mode & BYTE_MASK) {
        case 0:
            dest->unk_4B = source_record->unk_4B;
            dest->unk_50 = source_record->unk_50;
            dest->unk_54 = source_record->unk_54;
            dest->unk_58 = source_record->unk_58;
            dest->unk_5A = source_record->unk_5A;
            dest->fade.work |= 0x20;
            break;
        case 1:
            WorldPos_Copy(&dest->pos, &source_record->pos);
            break;
    }
}

/* func_800AC934 */
MATCH static void Battle_ClearActorEntry(u8 entry_id) {
    u8* entry = (u8*)Battle_FindActorEntry(entry_id);
    entry[0]  = 0;
    entry[1]  = 0;
    entry[2]  = 0;
    entry[3]  = 0;
    entry[4]  = 0;
}

/* One row of the enemy panel list: an enemy id and the live slots still to place. */
typedef struct BattleEnemyGroup {
    s16 id;
    s16 count;
} BattleEnemyGroup;

/* Groups the live enemy slots by enemy id, puts the largest group first, then opens one panel per
 * placed enemy down the column the battle's scroll direction selects. */
/* func_800AC964 */
MATCH void Battle_PlaceEnemyPanels(void) {
    BattleEnemyGroup groups[8];
    BattleEnemyGroup swap;
    u8               i;
    u8               j;
    u8               k;
    u8               total;
    u8               found;
    u8               panels;
    s32              panel;
    s32              x;
    s16              y;
    s16              saved_y;

    total = 0;
    for (i = 0; i < ARRAY_COUNT(groups); i++) {
        groups[i].id = -1;
    }
    for (i = 0; i < g_Battle.enemy_count; i++) {
        if (g_BattleEnemyBattlers[i].header.flags & 1) {
            found = 0;
            for (j = 0; j < total; j++) {
                if (groups[j].id == g_BattleEnemyBattlers[i].enemy_id.byte.type) {
                    found           = 1;
                    groups[j].count = groups[j].count + 1;
                    break;
                }
            }
            if (!found) {
                groups[total].id    = g_BattleEnemyBattlers[i].enemy_id.byte.type;
                groups[total].count = 1;
                total               = total + 1;
            }
        }
    }
    if (g_Battle.enemy_count >= 2) {
        for (j = 1; j < total; j++) {
            for (i = j - 1; i < total - 1; i++) {
                if (groups[i].count < groups[i + 1].count) {
                    swap          = groups[i];
                    groups[i]     = groups[i + 1];
                    groups[i + 1] = swap;
                }
            }
        }
    }
    x      = g_BattleEnemyPanelOrigins[g_Battle.scroll_dir][0];
    y      = g_BattleEnemyPanelOrigins[g_Battle.scroll_dir][1];
    panels = 0;
    /* The enemy panels take the slots from 0xC down, one per enemy the side shows. */
    if (g_Battle.scroll_dir >= 2) {
        for (i = 0; groups[i].id != -1; i++) {
            k       = 0;
            j       = groups[i].count;
            y       = y - 0x15;
            y       = y - ((j - 1) << 3);
            saved_y = y;
            for (; k < g_Battle.enemy_count; k++) {
                if (j == 0) {
                    break;
                }
                if (groups[i].id == g_BattleEnemyBattlers[k].enemy_id.byte.type) {
                    groups[i].count = groups[i].count - 1;
                    UI_PanelOpenTask(0xC - panels, 3);
                    j     = j - 1;
                    panel = panels;
                    panels++;
                    panel                                   = 0xC - panel;
                    g_UIPanelTasks[panel].mode              = 4;
                    g_UIPanelTasks[panel].state             = 0;
                    (&g_UIPanelTasks[panel])->u.addr.unk_10 = x;
                    g_UIPanelTasks[panel].pos.vx            = x;
                    (&g_UIPanelTasks[panel])->u.addr.unk_12 = y;
                    g_UIPanelTasks[panel].pos.vy            = y;
                    y                                       = y + 8;
                    g_UIPanelTasks[panel].v.gauge.slot      = k + 3;
                    g_UIPanelTasks[panel].v.gauge.w         = 0;
                    g_UIPanelTasks[panel].v.gauge.h         = 0;
                }
            }
            y = saved_y - 2;
        }
    } else {
        i = 0;
        while (1) {
            y = y + 0x15;
            y = y + (groups[i].count - 1) * 8;
            i++;
            /* The last group ends the list. */
            if (groups[i].id == -1) {
                break;
            }
            y = y + 2;
        }
        for (i = 0; groups[i].id != -1; i++) {
            k       = 0;
            j       = groups[i].count;
            y       = y - 0x15;
            y       = y - ((j - 1) << 3);
            saved_y = y;
            for (; k < g_Battle.enemy_count; k++) {
                if (j == 0) {
                    break;
                }
                if (groups[i].id == g_BattleEnemyBattlers[k].enemy_id.byte.type) {
                    groups[i].count = groups[i].count - 1;
                    UI_PanelOpenTask(0xC - panels, 3);
                    j     = j - 1;
                    panel = panels;
                    panels++;
                    panel                                   = 0xC - panel;
                    g_UIPanelTasks[panel].mode              = 4;
                    g_UIPanelTasks[panel].state             = 0;
                    (&g_UIPanelTasks[panel])->u.addr.unk_10 = x;
                    g_UIPanelTasks[panel].pos.vx            = x;
                    (&g_UIPanelTasks[panel])->u.addr.unk_12 = y;
                    g_UIPanelTasks[panel].pos.vy            = y;
                    y                                       = y + 8;
                    g_UIPanelTasks[panel].v.gauge.slot      = k + 3;
                    g_UIPanelTasks[panel].v.gauge.w         = 0;
                    g_UIPanelTasks[panel].v.gauge.h         = 0;
                }
            }
            y = saved_y - 2;
        }
    }
}

/* func_800ACF80 */
MATCH void Battle_ClearEnemyBattlers(void) {
    u8 i;

    for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
        g_BattleEnemyBattlers[i].header.flags = 0;
        g_BattleEnemyBattlers[i].header.mode  = 0;
        g_BattleEnemyBattlers[i].header.step  = 0;
        g_BattleEnemyBattlers[i].unk_03       = 0;
        g_BattleEnemyBattlers[i].unk_04       = 0;
    }
}

/* func_800ACFF4 */
MATCH void Actor_Clear(void) {
    SELF(PartyMember)->header.flags = 0;
    SELF(PartyMember)->header.mode  = 0;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.step     = 0;
    SELF(PartyMember)->pick.work    = 0;
}

/* @tests a specific bit in the bitmask array at D_80144F60.
 * Uses bit_index & 0xFFFF for index calculation.
 */
/* func_800AD044 */
MATCH u32 Battle_IsEnemyDefeated(u32 bit_index) {
    u32 byte_offset;
    u32 bit_mask;
    u32 flags;

    bit_index &= HALF_MASK;
    byte_offset = bit_index >> 5;
    byte_offset <<= 2;
    bit_mask = 1U << (bit_index & 0x1F);
    flags    = *(u32*)(((u8*)D_80144F60 + byte_offset));
    return (flags & bit_mask) != 0;
}

/* Sets the bit at bit_index in the D_80144F60 bitmask. */
/* func_800AD074 */
MATCH static void Battle_SetEnemyDefeated(u32 bit_index) {
    u32  word_index;
    u32* bit_words;

    bit_index &= HALF_MASK;
    word_index = bit_index >> 5;
    bit_words  = (u32*)D_80144F60;
    bit_words[word_index] |= (1U << (bit_index & 0x1F));
}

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
