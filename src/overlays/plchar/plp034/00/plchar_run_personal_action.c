/* plp034: run personal action. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptTeepo.inc.c"

/* func_801CF338 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CF37C */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

MATCH void func_801CF3C0(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (!(direction & 1)) {
        SELF(Actor)->direction = (direction - 1) & 7;
        if (!(func_801CFEAC() & BYTE_MASK)) {
            SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 7;
            if (!(func_801CFEAC() & BYTE_MASK)) {
                SELF(Actor)->direction = (SELF(Actor)->direction - 2) & 7;
            }
        }
    }
    /* FAKE: retail reads SND_SEPlay as void(s32). */
    ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + 0x100);
    Script_Request((((s32)(SELF(Actor)->direction - 1) / 2) + 0x42) & BYTE_MASK);
    SELF(Actor)->param.value = 0;
    SELF(Actor)->vars[3]     = 0;
    SELF(Actor)->counter     = 8;
    SELF(Actor)->vars[0]     = 1;
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
