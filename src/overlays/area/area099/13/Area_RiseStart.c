#include "area099_13.h"

/* func_801F2DAC */
MATCH void Area_RiseStart(void) {
    SELF(Actor)->unk_0A = 0x48;
    SELF(Actor)->unk_04 = 1;
    g_CurrentActor->unk_7E -= 2;
}
