/* plp026: run personal action. */
#include "plp026_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"
#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

/* func_801CFB30 */
MATCH static void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CFB50 */
MATCH static void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionModeRoutines, 2, g_Self);
}

/* func_801CFB94 */
MATCH static void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubModeRoutines, 3, g_Self);
}

MATCH static void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(func_801D06C4, PlChar_ProbeFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.h"
