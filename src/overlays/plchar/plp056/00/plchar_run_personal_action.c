/* plp056: run personal action. */
#include "plp056_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CF934 */
MATCH static void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CF954 */
MATCH static void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeHandlers, 2, g_Self);
}

/* func_801CF998 */
MATCH static void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeHandlers, 3, g_Self);
}

MATCH static void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801D04C8, PlChar_ProbeFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
