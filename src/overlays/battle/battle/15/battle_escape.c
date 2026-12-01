/* The escape command: the chance, the scroll out and back, success and failure. */
#include "battle_15.h"

static u8 Battle_CalcEscapeChance(s32 diff);

/* func_8009B274 */
MATCH void Battle_RunEscapeCommand(void) {
    g_BattleEscapeCommandStepHandlers[g_Battle.ui_step]();
}

/* Non-volatile alias for the battler count at 0x801462F0, read as the player
 * loop bound. FAKE: the volatile read keeps the bound load behind the slot
 * increment, retail loads it first; pure C reached 85.71% with the volatile
 * symbol and 98.06% with the alias.
 */

/* func_8009B2B0 */
MATCH void Battle_TryEscape(void) {
    u8* counter_byte;
    s32 slot;
    u32 player_sum;
    u32 enemy_sum;
    s32 roll;
    u8  counter;
    u32 divisor;

    counter_byte  = &g_Battle.outcome.attempts;
    player_sum    = 0;
    enemy_sum     = 0;
    counter       = *counter_byte + 1;
    *counter_byte = counter;
    if (BATTLE_IS_SCRIPTED()) {
        g_Battle.ui_step = g_Battle.ui_step + 1;
    } else if (counter >= 3) {
        g_Battle.ui_step = 2;
    } else {
        for (slot = 3; slot < COMBATANT_COUNT; slot++) {
            if (Battle_SlotIsBlocked((u8)slot) == 0) {
                enemy_sum += g_BattleEnemyBattlers[slot].stats.agility;
            }
        }
        divisor = g_Battle.living_enemy_count;
        enemy_sum /= divisor;

        for (slot = 0; slot < g_Battle.party_count; slot++) {
            if (Battle_SlotIsBlocked((u8)slot) == 0) {
                player_sum += g_Game.members[slot].chr.stats.agility;
            }
        }
        player_sum /= g_Battle.living_party_count;

        roll = Battle_CalcEscapeChance(player_sum - enemy_sum) & BYTE_MASK;
        if (roll >= RANDOM_MASK(0x3F)) {
            /* FAKE: keeps roll live across the compare so the slt result takes v0 as in retail; pure C best 98.06%,
             * no source spelling of the compare moves the result register. */
            FAKE_USE(roll);
            g_Battle.ui_step = 2;
        } else if (g_Battle.outcome.surprise == 1) {
            g_Battle.ui_step = 2;
        } else {
            g_Battle.ui_step = 1;
        }
    }
}

MATCH void func_8009B44C(void) {
    D_800B44D4[g_Battle.ui_mode]();
}

/* Seeds the battle work rows for the next phase: resets the scratch markers, folds the speed table into the
 * phase words, records the damage-delta shift, streams the three enemy slots and clears every active row's action
 * bytes. */
/* FAKE: retail takes the s32 view of the return value. */
/* func_8009B488 */
MATCH void Battle_StartEscapeScroll(void) {
    s32          speed_offset;
    u8           value;
    s32          count;
    u8           index;
    u8           state;
    volatile u8* phase;

    index                        = 2;
    g_BattleEventSlots[0].active = 0;
    func_801DE560(1, 0, 0, 60, (u8*)&D_801EB082);
    g_BattleMessageState = 1;
    speed_offset         = g_Battle.scroll_dir * index;
    g_AreaCameraSpeed    = 0x20;
    LOHU(g_AreaTargetCellX) += (s8)((u8*)g_BattleScrollDeltas)[speed_offset];
    value = ((u8*)g_BattleScrollDeltas)[speed_offset + 1];
    LOHU(g_AreaTargetCellY) += (s8)value;
    if (g_Battle.ui_step == 2) {
        g_AreaCameraHeightDelta = (((((s32 (*)(s32, s32))Area_HeightSample)(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed) - g_AreaCameraHeight) << 16) >> 21);
    } else {
        g_AreaCameraHeightDelta = 0;
    }
    EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    index = 5;
    if (g_Game.members[0].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(D_80145FB2, g_Game.members[0].u.turn.command.id);
    }
    if (g_Game.members[1].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[1].u.turn.choice, g_Game.members[1].u.turn.command.id);
    }
    if (g_Game.members[2].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[2].u.turn.choice, g_Game.members[2].u.turn.command.id);
    }
    count = 0;
    if (g_Battle.party_count != 0) {
        do {
            index = count & BYTE_MASK;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                g_Game.members[index].u.turn.command.type = 0;
                g_Game.members[index].header.mode         = 2;
                state                                     = g_Game.members[index].facing;
                g_Game.members[index].header.step         = 0;
                g_Game.members[index].sub.step            = 0;
                g_Game.members[index].pick.work           = 0;
                g_Game.members[index].facing              = state ^ 0x2;
            }
            count++;
        } while ((u32)(count & BYTE_MASK) < g_Battle.party_count);
    }
    phase = &g_Battle.ui_mode;
    *phase += 1;
}

/* func_8009B700 */
MATCH void Battle_ScrollEscapeOut(void) {
    volatile u16* scroll_a;
    volatile u16* scroll_b;
    u8            counter;
    s8            delta;
    u32           index;

    if (g_AreaCameraMoving == 0) {
        index             = g_Battle.scroll_dir;
        g_AreaCameraSpeed = 0x80;
        scroll_a          = &g_AreaTargetCellX;
        *scroll_a -= g_BattleScrollDeltas[index].x;
        counter          = g_Battle.ui_mode;
        delta            = g_BattleScrollDeltas[index].y;
        g_Battle.ui_mode = counter + 2;
        scroll_b         = &g_AreaTargetCellY;
        *scroll_b -= delta;
    }
}

/* func_8009B794 */
MATCH void Battle_ScrollEscapeBack(void) {
    volatile u16* scroll_a;
    volatile u16* scroll_b;
    u8            counter;
    s8            delta;
    u32           index;

    if (g_AreaCameraMoving == 0) {
        index             = g_Battle.scroll_dir;
        g_AreaCameraSpeed = 0x40;
        scroll_a          = &g_AreaTargetCellX;
        *scroll_a += g_BattleScrollDeltas[index].x;
        counter          = g_Battle.ui_mode;
        delta            = g_BattleScrollDeltas[index].y;
        g_Battle.ui_mode = counter + 1;
        scroll_b         = &g_AreaTargetCellY;
        *scroll_b += delta;
    }
}

/* arms every idle battler slot and starts the battle phase when the
 * battle scene has not been entered yet.
 */
/* FAKE: retail reads g_Battle.flags as volatile. */
/* func_8009B828 */
MATCH void Battle_FailEscape(void) {
    u8 i;
    u8 flags;

    if (g_AreaCameraMoving == 0) {
        func_801DAAE4();
        i = 0;
        while (i < g_Battle.party_count) {
            if (!Battle_SlotIsBlocked(i)) {
                flags                         = g_Game.members[i].facing;
                g_Game.members[i].header.mode = 2;
                g_Game.members[i].facing      = flags ^ 0x2;
                func_801DDFEC(i);
                func_801DD14C(i);
            }
            i++;
        }
        func_801D9484();
        func_801DE560(2, 0, 0, 45, UI_MessageGetText(0xF));
        g_BattleMode    = BATTLE_MODE_TURNS;
        g_BattleStep    = 0;
        g_BattleSubStep = 0;
        g_BattleUIStep  = 0;
        g_BattleUIState = 0;
        g_Battle.flags |= 8;
    }
}

MATCH void func_8009B964(void) {
    D_800B44E4[g_Battle.ui_mode]();
}

/* func_8009B9A0 */
MATCH static void Battle_SucceedEscape(void) {
    s32          count;
    u8           index;
    volatile u8* cell;

    if (g_AreaCameraMoving == 0) {
        count = 0;
        Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed));
        do {
            index = (count & BYTE_MASK);
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[index]);
            count++;
        } while ((count & BYTE_MASK) < 8U);
        Battle_ClearEnemyBattlers();
        func_801D9484();
        func_801DE560(2u, 0u, 0u, 45u, UI_MessageGetText(0x10));
        cell = &g_Battle.ui_mode;
        cell[0] += 1;
    }
}

/* func_8009BA7C */
MATCH static void Battle_EndEscape(void) {
    if (g_Battle.outcome.event_flags == 0) {
        g_Battle.phase.mode     = BATTLE_MODE_RESULT;
        g_AreaCameraSpeed       = 0;
        g_Battle.phase.step     = 3;
        g_Battle.phase.sub_step = 0;
        g_Battle.ui_step        = 0;
        g_Battle.ui_mode        = 0;
    }
}

/* maps an agility difference to an escape threshold: table value for
 * the 16-wide bucket of diff + 0x20, +8 when the flag byte is 2, +8 when a live
 * slot has bit 0x2000 set, capped at 0x40.
 */
/* func_8009BACC */
MATCH static u8 Battle_CalcEscapeChance(s32 diff) {
    u8 result;
    u8 slot;

    result = 0;
    diff += 0x20;
    diff = diff / 16;
    if (diff < 0) {
        result = 0x1C;
    }
    if (diff >= 6) {
        result = 0x38;
    }
    if (result == 0) {
        result = g_BattleEscapeThresholds[diff];
    }
    if (g_Battle.outcome.attempts == 2) {
        result += 8;
    }
    for (slot = 0; slot < g_Battle.party_count; slot++) {
        if (!Battle_SlotIsBlocked(slot) && HAS_STATUS(g_Game.members[slot], 0x2000)) {
            result += 8;
            break;
        }
    }
    result = MIN(result, 0x40);
    return result;
}
