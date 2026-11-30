/* plp578: spawned actor turn. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.h"

/* func_801CF868 */
MATCH static void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnModeHandlers, 2, g_Self);
}

/* func_801CF8AC */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.h"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.h"

/* func_801CFA30 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CFA74 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
