#include "engine/slus/slus.h"

/* Decrements g_UIMessageStateTimer and clears g_UIMessageState when it reaches zero. */
/* func_80150E14 */
MATCH void UI_MessageTickChoiceTimer(void) {
    u8 frames_left;

    frames_left            = g_UIMessageState.count - 1;
    g_UIMessageState.count = frames_left;
    if ((frames_left & BYTE_MASK) == 0) {
        g_UIMessageState.state = 0;
    }
}
