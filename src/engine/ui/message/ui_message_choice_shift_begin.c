#include "engine/slus/slus.h"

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
