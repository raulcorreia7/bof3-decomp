/* plp578: plchar spawn actor. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF65C */
MATCH void PlChar_UpdateNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK_CELL(g_PlCharNinaAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
