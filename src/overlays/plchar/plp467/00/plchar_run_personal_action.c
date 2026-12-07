/* plp467: run personal action. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptPeco.inc.c"

/* func_801CE82C */
MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CE84C */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CE890 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

/* func_801CE8D4 */
MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801CF3C0, PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
