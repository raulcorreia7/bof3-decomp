/* plp578: plchar spawn actor. */
#include "plp578_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

/* func_801CF65C */
MATCH void PlChar_RunNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteModeStepRoutines, 2, g_Self);
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/plchar/shared/PlChar_StartTurn.h"
