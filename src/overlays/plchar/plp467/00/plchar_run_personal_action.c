/* plp467: run personal action. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptPeco.h"

/* func_801CE82C */
MATCH static void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CE84C */
MATCH static void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeRoutines, 2, g_Self);
}

/* func_801CE890 */
MATCH static void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeRoutines, 3, g_Self);
}

MATCH static void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801CF3C0, PlChar_ProbeFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
