/* plp567: run personal action. */
#include "plp567_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CEC0C */
MATCH static void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CEC2C */
MATCH static void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeHandlers, 2, g_Self);
}

/* func_801CEC70 */
MATCH static void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeHandlers, 3, g_Self);
}

MATCH static void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801CF7A0, PlChar_ProbeFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
