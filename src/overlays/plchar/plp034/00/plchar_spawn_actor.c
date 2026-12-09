/* plp034: spawn actor. */
#include "plp034_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF12C */
MATCH void PlChar_UpdateTeepoRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharTeepoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
