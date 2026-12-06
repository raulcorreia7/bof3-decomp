/* The damage numbers and their rolling digits. */
#include "battle_03.h"

static void Battle_DrawRollingDigits(u8 palette);

/* func_801E5CA4 */
MATCH void Battle_UpdateDamageNumber(void) {
    StepHandlers5 handlers;
    BattleEffect* slot;
    BattleEffect* work;

    handlers = g_BattleDamageNumberStepHandlers;
    handlers.steps[D_801EC2E0->header.mode]();
    if (ACTOR_IN_USE(*SELF(PartyMember))) {
        switch (D_801EC2E0->detail.label) {
            case 0:
                slot = D_801EC2E0;
                if (slot->header.mode < 3U) {
                    Battle_DrawRollingDigits(slot->palette);
                } else {
                    Battle_DrawNumber((COORD_INT(slot->pos.x) - 0xC), COORD_INT(slot->pos.y), slot->palette, slot->target_index.capture_count);
                }
                break;
            case 1:
                work = D_801EC2E0;
                Battle_DrawDamageLabel(COORD_INT(work->pos.x), COORD_INT(work->pos.y), work->palette, 2);
                break;
            case 2:
                work = D_801EC2E0;
                Battle_DrawDamageLabel(COORD_INT(work->pos.x), COORD_INT(work->pos.y), work->palette, 1);
                break;
            case 3:
                work = D_801EC2E0;
                Battle_DrawDamageLabel(COORD_INT(work->pos.x), COORD_INT(work->pos.y), work->palette, 0);
                break;
            case 4:
                break;
        }
    }
}

/* func_801E5E2C */
#ifdef NON_MATCHING
NON_MATCHING void Battle_StartDamageNumber(void) {
    BattleEffect* slot;
    BattleEffect* work;
    BattleEffect* check;
    BattleEffect* current;
    PartyMember*  source;
    s16           type;
    s32           divisor;
    u8            digits;
    u8            offset;
    u8            member;
    /* FAKE: retail holds the x offset byte in v1 and the screen x in v0; unpinned they swap. */
    FAKE_REG(s8, x_offset, "v1");
    s16 y;

    slot   = D_801EC2E0;
    source = slot->target.party;
    if (source->slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        u32 x_index;
        u32 y_index;

        x_index                = (source->facing * 2) + (source->unk_2C.value * 8);
        x_offset               = g_BattlePanelOffsets[x_index];
        COORD_INT(slot->pos.x) = source->screen_x.value + (s8)x_offset;
        source                 = slot->target.party;
        y_index                = (source->facing * 2) + (source->unk_2C.value * 8);
        offset                 = (g_BattlePanelOffsets + 1)[y_index];
    } else {
        type                   = source->slot - BATTLE_PARTY_CHARACTERS_COUNT;
        x_offset               = g_BattleEnemyBattlers[type].panel_offset_x;
        COORD_INT(slot->pos.x) = source->screen_x.value + (s8)x_offset;
        source                 = slot->target.party;
        type                   = source->slot - BATTLE_PARTY_CHARACTERS_COUNT;
        offset                 = g_BattleEnemyBattlers[type].panel_offset_y;
    }
    y = source->screen_y.value;
    /* FAKE: keeps the screen y read ahead of the offset sign extension, as retail. */
    FAKE_ORDER_FENCE();
    /* FAKE: holds the running-slot reload below this store, as retail orders them. */
    FAKE_VOLATILE(s16, COORD_INT(slot->pos.y)) = y + (s8)offset;
    /* The running slot can change hands, so re-read it before each phase. */
    check                                      = D_801EC2E0;
    if (check->param.vars == 1) {
        COORD_INT(check->pos.y) -= 9;
    }
    divisor = 0x64;
    /* Drop a decimal place per pass until the value still fits the divisor. */
    current = D_801EC2E0;
    for (digits = 2; digits != 0; digits--) {
        if ((current->target_index.target_index / (divisor & BYTE_MASK)) > 0) {
            break;
        }
        divisor = (divisor & BYTE_MASK) / 10u;
    }
    member = current->target.party->slot;
    if (member < BATTLE_PARTY_CHARACTERS_COUNT) {
        g_Game.members[member].u.turn.damage_flags.value |= BATTLER_DAMAGE_NUMBER;
    } else {
        ENEMY_COMBATANT(member).turn.damage_flags.value |= BATTLER_DAMAGE_NUMBER;
    }
    /* The slot pointer is live, so each write reads the running slot again. */
    D_801EC2E0->timer     = digits;
    D_801EC2E0->arg.count = 8;
    work                  = D_801EC2E0;
    work->depth           = 0;
    work->header.mode += 1;
}
#else
INCLUDE_ASM(Battle_StartDamageNumber);
#endif

/* func_801E6088 */
MATCH void Battle_HoldDamageNumber(void) {
    if (D_801EC2E0->arg.count-- == 0) {
        D_801EC2E0->header.mode++;
        D_801EC2E0->arg.count = 4;
    }
}

/* func_801E60DC */
MATCH void Battle_RiseDamageNumber(void) {
    BattleEffect* slot;
    BattleEffect* work;
    u8            count;

    slot = work = D_801EC2E0;
    slot->pos.y.fixed += TO_COORD(4);
    count           = slot->arg.count;
    slot->arg.count = count + 0xFF;
    if (count == 0) {
        D_801EC2E0->header.mode += 1;
        slot          = D_801EC2E0;
        slot->vars[0] = 0x8000;
        slot->vars[1] = 0xFFFA0000;
        slot->vars[4] = COORD_INT(slot->pos.y);
        slot->vars[3] = COORD_INT(slot->pos.x);
    }
}

/* func_801E6154 */
MATCH void Battle_BounceDamageNumber(void) {
    BattleEffect* work;
    BattleEffect* new_var;

    work = D_801EC2E0;
    if ((COORD_INT(work->pos.y) >= work->vars[4]) && (work->vars[3] != COORD_INT(work->pos.x))) {
        work->arg.count = 10;
        D_801EC2E0->header.mode++;
    } else {
        work = new_var = D_801EC2E0;
        work->pos.x.fixed += work->vars[0];
        new_var->pos.y.fixed += new_var->vars[1];
        new_var->vars[1] += 0x14000;
    }
}

/* counts the queued slot's step byte down and, on expiry, clears the
 * 0x80 bit of the flag record selected by the slot owner's index before running
 * the queued step.
 */
/* func_801E61F0 */
MATCH void Battle_EndDamageNumber(void) {
    BattleEffect* work;
    u8            count;
    u8            index;

    work            = D_801EC2E0;
    count           = work->arg.count;
    work->arg.count = count + 0xFF;
    if (count == 0) {
        index = D_801EC2E0->target.party->slot;
        if (index < 3) {
            g_Game.members[index].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_NUMBER;
        } else {
            ENEMY_COMBATANT(index).turn.damage_flags.value &= ~BATTLER_DAMAGE_NUMBER;
        }
        Effect_Reset();
    }
}

/* This module draws digit glyphs at signed y coordinates. */

/* Queued-slot fields driving the rolling digit display. */
typedef struct {
    u8  pad_00[0x0A];
    s8  last_digit;
    u8  pad_0b[0x27];
    s16 digit;
    u8  pad_34[2];
    u16 x;
    u8  pad_38[2];
    s16 y;
} BattleDigitRoll;

MATCH static void Battle_DrawRollingDigits(u8 palette) {
    BattleDigitRoll* view;
    BattleDigitRoll* loop_view;
    s16              counter;
    s16              current_digit;
    s8               digit_index;

    view        = (BattleDigitRoll*)D_801EC2E0;
    counter     = (view->digit + 1);
    view->digit = counter % 10;

    if ((digit_index = view->last_digit) >= 0) {
        do {
            loop_view     = (BattleDigitRoll*)D_801EC2E0;
            current_digit = loop_view->digit;
            Battle_DrawNumber((loop_view->x - digit_index * 8 - 12), loop_view->y, palette, ((current_digit + digit_index) % 10));
        } while (--digit_index >= 0);
    }
}
