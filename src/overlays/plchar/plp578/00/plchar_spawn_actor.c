/* plp578: plchar spawn actor. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

/* func_801CF65C */
MATCH static void PlChar_RunNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
