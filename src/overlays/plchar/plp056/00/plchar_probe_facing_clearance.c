/* plp056: probe facing clearance. */
#include "plp056_00.h"
#include "engine/game/00/game_00.h"

/* func_801D066C */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801D07D0 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801D0814 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
