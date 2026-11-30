/* plp478: plchar spawn actor. */
#include "plp478_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

/* func_801CF27C */
MATCH static void PlChar_RunNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteModeRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnNinaAdult.h"
