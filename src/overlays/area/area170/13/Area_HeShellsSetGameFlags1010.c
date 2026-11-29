#include "area170_13.h"

/* Set the shared game work word's 0x1000 and 0x10 flags. */
/* func_801F4A7C */
MATCH void Area_HeShellsSetGameFlags1010(void) {
    g_GameFlags |= 0x1010; /* 0x1000 is set by func_801BFF9C; Game_LeaderSwitchRequest reads 0x10 */
}
