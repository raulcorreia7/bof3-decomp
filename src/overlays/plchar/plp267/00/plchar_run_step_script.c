/* plp267: plchar run step script. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CEE28 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeHandlers, step, g_Self);
}

/* func_801CEE6C */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeHandlers, sub_step, g_Self);
}

MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801CF99C, PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
