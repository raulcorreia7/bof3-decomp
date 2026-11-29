#include "area120_13.h"

/* func_801F3B28 */
MATCH void Area_GaistPulseWaitBattle(void) {
    if (g_GameEntryStateWord == 0x50005) {
        SELF(Actor)->header.step += 1;
    }
    Area_GaistDrawPulse(0x80, 0x40, 1, 0);
}
