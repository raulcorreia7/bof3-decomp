#include "area170_13.h"

/* func_801F2D3C */
MATCH void Area_HeShellsDialStart(void) {
    SELF(Actor)->header.mode++;
    SELF(Actor)->screen_x = 5;
    SELF(Actor)->unk_4C   = (s32)&D_801F5990[SELF(Actor)->unk_06];
}
