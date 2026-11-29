#include "batl_end_00.h"

/* func_801EEEE0 */
MATCH void Battle_AdvanceUIModeOnPress(void) {
    if (g_PadStates[0].held != 0) {
        volatile u8* counter = &g_Battle.ui_mode;
        *counter += 1;
    }
}
