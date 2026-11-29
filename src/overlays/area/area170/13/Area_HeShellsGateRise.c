#include "area170_13.h"

/* func_801F45E4 */
MATCH void Area_HeShellsGateRise(void) {
    u16 value;

    value                 = SELF(Actor)->screen_y + 0x20;
    SELF(Actor)->screen_y = value;
    if ((s16)value >= 0x100) {
        Area_CellSetPalette(9, 15);
        Actor_Clear();
    }
    Area_HeShellsDrawGate(0);
}
