/* plp349: run personal action. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_RunStepScriptTeepo.h"

/* func_801CE610 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeStepRoutines, 2, g_Self);
}

/* func_801CE654 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeRoutines, 3, g_Self);
}

MATCH void func_801CE698(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (!(direction & 1)) {
        SELF(Actor)->direction = (direction - 1) & 7;
        if (!(func_801CF184() & 0xFF)) {
            SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 7;
            if (!(func_801CF184() & 0xFF)) {
                SELF(Actor)->direction = (SELF(Actor)->direction - 2) & 7;
            }
        }
    }
    /* FAKE: retail reads SND_SEPlay as void(s32). */
    ((void (*)(s32))SND_SEPlay)(SELF(Actor)->unk_2C + 0x100);
    Script_Request((((s32)(SELF(Actor)->direction - 1) / 2) + 0x42) & 0xFF);
    SELF(Actor)->param.unk_0B = 0;
    SELF(Actor)->unk_06       = 0;
    SELF(Actor)->unk_0A       = 8;
    SELF(Actor)->unk_03       = 1;
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
