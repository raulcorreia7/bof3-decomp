/* plp016: plchar run step script peco. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptPeco.h"

/* func_801CF70C */
MATCH static void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CF72C */
MATCH static void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeRoutines, 2, g_Self);
}

/* func_801CF770 */
MATCH static void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeRoutines, 3, g_Self);
}

MATCH static void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801D02A0, PlChar_ProbeFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
