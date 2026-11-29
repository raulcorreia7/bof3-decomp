#include "area172_13.h"

/* func_801F3374 */
MATCH void Area_TeepoRingEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_ScenarioState.step = 0x14;
        Actor_Clear();
    }
}
