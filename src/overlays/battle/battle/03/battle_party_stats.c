/* The party member records of a battle: experience, slots, stats kept for the end. */
#include "battle_03.h"

static u8 Battle_IsExpRecipient(u8 battler_index);

/* func_801DD59C */
MATCH s32 Battle_GivePartyExp(s32 exp_gain) {
    u32 i;
    u32 index;

    i = 0;
    if (g_Battle.party_count != 0u) {
        do {
            index = i & BYTE_MASK;
            if (Battle_IsExpRecipient(index) != 0u) {
                if ((g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[index].chr.character_id)].exp +
                     exp_gain) <= 0x98967Eu) {
                    g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[index].chr.character_id)].exp +=
                        exp_gain;
                } else {
                    g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[index].chr.character_id)].exp =
                        9999999;
                }
            }
            i += 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    return exp_gain;
}

/* refreshes one local record's activation and reports whether its
 * `0x400` flag is clear.
 */
/* func_801DD704 */
MATCH static u8 Battle_IsExpRecipient(u8 battler_index) {
    u32 flags;

    if (Battle_SlotIsBlocked(battler_index) == 0u) {
        flags = g_Game.members[battler_index].u.turn.action_flags.value & BATTLER_ACTION_SELECT_EXCLUDED;
        return flags == 0u;
    }
    return 0u;
}

/* func_801DD760 */
MATCH static u8* Battle_GetBattlerRecord(u8 battler_index) {
    if (BATTLER_IS_PLAYER(battler_index)) {
        return (u8*)&g_Game.members[battler_index];
    }

    return g_BattleEnemies + ((battler_index * 36u - battler_index) * 8u);
}

/* func_801DD7AC */
MATCH u8 Battle_GetCharacterSlot(s32 selector) {
    u8 slot = g_CharSlot[selector & BYTE_MASK];

    if ((slot & BYTE_MASK) == 7) {
        slot = 0;
    }
    return slot;
}

/* func_801DD7D8 */
MATCH s32 Battle_WrapTargetIndex(s32 max_index, s32 min_index, s32 index) {
    s32 low_below_current;

    low_below_current = max_index < index;
    if (min_index > index) {
        return max_index;
    }
    if (low_below_current) {
        return min_index;
    }
    return index;
}

/* func_801DD800 */
MATCH void Battle_UpdateBlink(void) {
    u8* blink;

    u8 level;
    /* FAKE: the -2 operand is a live copy in a1 in the retail tail. */
    FAKE_REG(u8, keep, "a1");
    /* FAKE: v0 holds the step result so a0/a1 stay live at the latch compare. */
    FAKE_REG(u8, next, "v0");

    blink = &g_Battle.blink;
    level = *blink;
    if (level > 0x1Eu) {
        g_Battle.blink_down = 1;
    }
    keep = level;
    if (level == 0) {
        g_Battle.blink_down = 0;
    }
    if (g_Battle.blink_down == 1) {
        next = keep - 2;
    } else {
        next = level + 2;
    }
    *blink = next;
}

/* func_801DD858 */
MATCH void Battle_PlayEffectSE(u32 effect_index) {
    uptr base;
    uptr addr;

    effect_index &= BYTE_MASK;
    base = (uptr)D_801EAFD0;
    addr = base + effect_index * 6u;
    SND_SEPlay(*(u16*)((g_Game.current->script_section.value * 2u + addr)));
}

/* Byte-displacement views over the per-battler local records (stride 0x140,
 * the PartyMember array) and the ability template records (stride 0xA4).
 * g_Game.members comes from battle_03.h; the rest are field bases. */

/* func_801DD8AC */
MATCH void Battle_SaveMemberStats(u32 battler_index) {
    s32 character_index;
    u16 flags;

    battler_index &= BYTE_MASK;
    if ((g_Game.members[battler_index].header.flags & 0x1u) != 0u) {
        character_index                                  = g_Game.members[battler_index].character_index;
        g_SaveData.characters[character_index].hp        = g_Game.members[battler_index].chr.hp;
        g_SaveData.characters[character_index].ap        = g_Game.members[battler_index].chr.ap;
        g_SaveData.characters[character_index].willpower = g_Game.members[battler_index].chr.willpower;
        flags                                            = g_Game.members[battler_index].chr.status & 0x60A0u;
        g_Game.members[battler_index].chr.status         = flags;
        g_SaveData.characters[character_index].status    = flags;
    }
}

/* Enemy action values, one u16 per 0x118-byte enemy row. */
/* Enemy base halfwords, one u16 per 0x118-byte enemy row. */

/* func_801DD978 */
MATCH void Battle_PickTopLevelEnemy(void) {
    u8  max;
    u8  slot;
    u8  result;
    u16 min;
    u16 value;
    u16 base;
    u16 first;

    max = 0u;
    for (slot = 3u; slot < 11u; slot += 1u) {
        if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0u) {
            value = ENEMY_COMBATANT((slot & BYTE_MASK)).level;
            if (max < value) {
                max = value;
            }
        }
    }

    min    = 0xFFFFu;
    result = 0u;
    for (slot = 3u; slot < 11u; slot += 1u) {
        if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0u) {
            first = ENEMY_COMBATANT((slot & BYTE_MASK)).level;
            if (max == first) {
                base = ENEMY_COMBATANT((slot & BYTE_MASK)).hp;
                if (base <= min) {
                    min    = base;
                    result = slot;
                }
            }
        }
    }

    g_Battle.target_selector = result;
}
