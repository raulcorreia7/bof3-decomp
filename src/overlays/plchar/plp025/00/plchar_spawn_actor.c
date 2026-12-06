/* plp025: spawn actor. */
#include "plp025_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF12C */
MATCH void PlChar_UpdateGarrRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
