#include "engine/slus/slus.h"

/* FAKE: barrier holds the handler-pointer stores after the ra spill so the prologue store stays in the second slot. */
/* func_80151A98 */
/* Runs the ramp handler that the choice step selects, then counts the choice timer down unless it is 0xFFFF. */
/* func_80151A98 */
MATCH void UI_MessageChoiceRampUpdate(void) {
    Callback table[2] = {UI_MessageChoiceRampBegin, UI_MessageChoiceRampStep};

    table[g_UIMessageState.choice_step]();
    if (g_UIMessageState.choice_timer != 0xFFFFu) {
        g_UIMessageState.choice_timer -= 1;
    }
}

/* func_80151B08 */
/* Raises the request-pending flag and, with no request pending, arms the choice timer and moves to the ramp step. */
/* func_80151B08 */
MATCH void UI_MessageChoiceRampBegin(void) {
    u16* counter = (u16*)&g_UIMessageState.flags;

    *counter |= FRONTEND_FLAG_REQUEST_PENDING;
    if (g_UIMessageState.choice_timer == 0) {
        g_UIMessageState.choice_timer = 1;
        g_UIMessageState.choice_step  = g_UIMessageState.choice_step + 1;
    }
}

/* func_80151B50 */
/* Moves the cue counter by 2 (down in choice mode 2, up otherwise) until it crosses zero, then clears the mode and the pending flag. */
/* func_80151B50 */
MATCH void UI_MessageChoiceRampStep(void) {
    u16 ramp;

    if (g_UIMessageChoiceTimer == 0) {
        if (g_UIMessageChoiceMode == 2) {
            ramp       = D_801490C8 - 2;
            D_801490C8 = ramp;
            if ((ramp << 0x10) < 0) {
                D_801490C8            = 0;
                g_UIMessageChoiceMode = 0;
                g_UIWindowChannel &= ~FRONTEND_FLAG_REQUEST_PENDING;
            }
        } else {
            ramp       = D_801490C8 + 2;
            D_801490C8 = ramp;
            if ((ramp << 0x10) > 0) {
                D_801490C8            = 0;
                g_UIMessageChoiceMode = 0;
                g_UIWindowChannel &= ~FRONTEND_FLAG_REQUEST_PENDING;
            }
        }
        g_UIMessageChoiceTimer = 1;
    }
}

#define BOB   (D_801490BA_byte)
#define BLINK (D_801490BB_byte)

/* Steps the menu cursor bob and its blink timer. */
/* UI_MessageChoiceBob */
/* func_80151C00 */
MATCH static void UI_MessageChoiceBob(void) {
    s8  pos;
    u16 timer;
    u8* step = &g_UIMessageChoiceStep;

    if (*step != 0) {
        if (BOB == 3) {
            *step -= 1;
            return;
        }
        pos = BOB + 1;
    } else {
        if (BOB == -3) {
            *step += 1;
            return;
        }
        pos = BOB - 1;
    }
    /* FAKE: the loop keeps the retail pos register and store order. */
    do {
        BOB = pos;
    } while (0);
    if (g_UIMessageWindow.cue_timer == 0) {
        BLINK += (u8)g_UIMessageWindow.cue_counter;
        switch ((s8)BLINK) {
            case 0:
                g_UIMessageWindow.cue_timer = 15;
                /* FAKE: the barrier keeps the timer load below the cue_timer store. */
                FAKE_BARRIER();
                timer                         = g_UIMessageChoiceTimer;
                g_UIMessageWindow.cue_counter = -1;
                if (timer != 0xFFFF) {
                    /* FAKE: 0xFFFF keeps retail's addu; the u16 store wraps it to timer - 1. */
                    g_UIMessageChoiceTimer = timer + 0xFFFF;
                    if (timer == 0) {
                        g_UIMessageChoiceMode = 0;
                        BLINK                 = 0;
                        BOB                   = 0;
                    }
                }
                break;
            case -10:
                g_UIMessageWindow.cue_timer   = 15;
                g_UIMessageWindow.cue_counter = 1;
                break;
            default:
                g_UIMessageWindow.cue_timer = 3;
                break;
        }
    } else {
        g_UIMessageWindow.cue_timer--;
    }
}

/* func_80151D3C */
/* Runs the shift handler that the choice step selects. */
/* func_80151D3C */
MATCH void UI_MessageChoiceShiftUpdate(void) {
    Callback table[2] = {UI_MessageChoiceShiftBegin, UI_MessageChoiceShiftStep};

    table[g_UIMessageState.choice_step]();
}

/* func_80151D8C */
/* Shifts the cue counter left by four, copies the choice timer beside it and moves to the shift step. */
/* func_80151D8C */
MATCH void UI_MessageChoiceShiftBegin(void) {
    u16* counter;
    u16  shifted;
    u8   next;

    counter               = (u16*)&D_801490C8;
    next                  = g_UIMessageChoiceStep + 1;
    shifted               = *counter << 4;
    *counter              = shifted;
    D_801490CA            = g_UIMessageChoiceTimer;
    g_UIMessageChoiceStep = next;
}

/* func_80151DCC */
/* Advances the second cue word by the counter and the carry byte by its high byte; once the byte is non-negative it clears it and the choice mode. */
/* func_80151DCC */
MATCH void UI_MessageChoiceShiftStep(void) {
    u8* bb;
    s16 delta;
    u8  value;

    bb         = D_801490BB;
    value      = bb[0] + (D_801490CA >> 8);
    delta      = D_801490C8;
    bb[0]      = value;
    D_801490CA = D_801490CA + delta;
    if ((s8)value >= 0) {
        bb[0]                 = 0;
        g_UIMessageChoiceMode = 0;
    }
}
