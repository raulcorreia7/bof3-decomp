#include "engine/slus/slus.h"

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
