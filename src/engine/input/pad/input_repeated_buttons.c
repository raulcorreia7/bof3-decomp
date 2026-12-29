#include "engine/slus/slus.h"

/* Decodes repeatable pad input: a new press reloads the repeat countdown with 12 frames and snapshots the held buttons, returned this frame. */
/* func_8014E640 */
MATCH s32 INPUT_GetRepeatedButtons(s32 button_mask) {
    u16 repeat_mask;
    u16 counter;

    if (button_mask & HALF_MASK) {
        g_InputRepeatDelay   = 12;
        g_InputRepeatButtons = g_PadStates[0].held;
        return g_PadStates[0].held;
    }

    repeat_mask = g_InputRepeatButtons;
    if (repeat_mask & g_PadStates[0].held) {
        counter            = g_InputRepeatDelay - 1;
        g_InputRepeatDelay = counter;
        if ((Shl32(counter, 16)) == 0) {
            g_InputRepeatDelay   = 3;
            g_InputRepeatButtons = g_PadStates[0].held;
            return g_PadStates[0].held;
        }
    }

    return 0;
}
