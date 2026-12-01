/* plp457: run step script. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH void PlChar_RunMomoRouteMode(void) {
    SYS_DISPATCH_TASK(D_801CF90C, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.h"
