/* plp278: plchar spawn actor. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF858 */
MATCH void PlChar_RunNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteModeHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
