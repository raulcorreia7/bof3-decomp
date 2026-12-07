/* The turn queue: cancelling and inserting a turn. */
#include "battle_03.h"

/* Rotate one signed work pair according to the mode byte. */
static inline void Battle_RotateWorkPair(PartyMember* work, s32 offset_a, s32 offset_b) {
    s32 new_a;
    s32 new_b;
    s32 mode;

    mode = work->facing;
    if (mode == 1) {
        goto mode_1; /* swap and negate: (a, b) -> (-b, a) */
    }
    if (mode < 2) {
        return;
    }
    if (mode == 2) {
        goto mode_2; /* negate both: (a, b) -> (-a, -b) */
    }
    if (mode == 3) {
        goto mode_3; /* swap and negate first: (a, b) -> (b, -a) */
    }
    return;

mode_1:
    new_a = -FIELD(s32, work, offset_b);
    new_b = FIELD(s32, work, offset_a);
    goto done; /* shared store of the new pair */

mode_2:
    new_a = -FIELD(s32, work, offset_a);
    new_b = -FIELD(s32, work, offset_b);
    goto done; /* shared store of the new pair */

done:
    FIELD(s32, work, offset_a) = new_a;
    FIELD(s32, work, offset_b) = new_b;
    return;

mode_3:
    {
        s32 old_a;
        s32 old_b;

        old_a                      = FIELD(s32, work, offset_a);
        old_b                      = FIELD(s32, work, offset_b);
        mode                       = old_a;
        FIELD(s32, work, offset_a) = old_b;
        FIELD(s32, work, offset_b) = -mode;
    }
}

/* clears the small local/enemy action scratch flags for one battler
 * and removes it from the ranked owner list if present.
 */
/* func_801DD14C */
MATCH void Battle_CancelTurn(u8 battler_index) {
    u8 index;

    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_DEFENDING;
        g_Game.members[battler_index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
        g_Game.members[battler_index].u.turn.action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
    } else {
        u32 damage_flags                                       = ENEMY_COMBATANT(battler_index).turn.damage_flags.value;
        ENEMY_COMBATANT(battler_index).turn.command.type       = BATTLE_COMMAND_EXAMINE;
        ENEMY_COMBATANT(battler_index).turn.damage_flags.value = damage_flags & ~2u;
    }

    index = 0u;
    while (index < *(&g_Battle.turn_count)) {
        if (battler_index == g_Battle.turn_order[index]) {
            g_Battle.turn_order[index] = GAME_NONE;
        }
        index += 1u;
    }
}

/* func_801DD26C */
MATCH void Battle_InsertTurnFirst(s8 battler) {
    volatile u8* cursor_cell                = &g_Battle.turn_cursor;
    s32          cursor                     = cursor_cell[0] - 1;
    cursor_cell[0]                          = cursor;
    g_Battle.turn_order[cursor & BYTE_MASK] = battler;
}

/* func_801DD29C */
MATCH void Battle_QueueAttackCommands(void) {
    s8* p;
    s8* r;
    u8  v;

    p = &g_Battle.command_count;
    if (*p < 3) {
        r = p;
        while (*r < 3) {
            v = D_801462F6[*r];
            if ((v & BYTE_MASK) == GAME_NONE) {
                break;
            }
            ((u8*)r)[-0x15]                                       = v;
            g_Game.members[(v & BYTE_MASK)].u.turn.command.type   = BATTLE_COMMAND_ATTACK;
            g_Game.members[((u8*)r)[-0x15]].u.turn.command.target = 3;
            ((u8*)r)[0] += 1;
        }
    }
}

/* func_801DD350 */
MATCH void Effect_RotatePosition(PartyMember* work) {
    Battle_RotateWorkPair(work, 0x0C, 0x10);
}

MATCH void func_801DD3CC(PartyMember* work) {
    Battle_RotateWorkPair(work, 0x18, 0x1C);
}

/* The battle-local work pointer cell lives in normal RAM, not scratchpad;
 * reads of the cell itself are ordinary loads in the original code.
 */

/* reports whether the current local work is eligible for the queued
 * branch, optionally applying the reprisal-pending gate and one random threshold.
 */
/* func_801DD448 */
MATCH u8 Battle_CanPartyReprisal(void) {
    PartyMember*  work;
    volatile u16* gate;
    u16           gate_flags;
    u8            threshold;

    gate       = &g_Battle.flags;
    gate_flags = *gate;
    if ((gate_flags & BATTLE_STATE_REPRISAL_PENDING) != 0u) {
        *gate = gate_flags & ~BATTLE_STATE_REPRISAL_PENDING;
        return 0u;
    }

    work = g_Game.current;
    if ((work->u.turn.damage_flags.value & BATTLER_DAMAGE_EXAMINING) != 0u) {
        return 0u;
    }
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        return 0u;
    }
    if (HAS_STATUS(*work, 0x4864u)) {
        return 0u;
    }
    if ((LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) && (g_Battle.action_id == ABILITY_TIMED_BLOW)) {
        return 0u;
    }

    if ((g_Battle.action_lock != 0u) && ((g_Game.current->u.turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 0u;
    }

    work = g_Game.current;
    if ((work->u.turn.damage_flags.value & BATTLER_DAMAGE_REPRISAL) == 0u) {
        threshold = work->chr.stats.reprisal_chance;
        return (RANDOM_PERCENT()) < threshold;
    }
    return 1u;
}
