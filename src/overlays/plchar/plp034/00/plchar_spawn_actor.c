/* plp034: spawn actor. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

/* func_801CF12C */
MATCH void PlChar_RunTeepoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharTeepoRouteModeStepRoutines, 2, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.h"
