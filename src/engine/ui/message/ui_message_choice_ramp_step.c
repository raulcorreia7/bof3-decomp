#include "engine/slus/slus.h"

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
