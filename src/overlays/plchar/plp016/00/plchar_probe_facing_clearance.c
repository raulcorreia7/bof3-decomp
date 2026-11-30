/* plp016: probe facing clearance. */
#include "plp016_00.h"
#include "engine/game/00/game_00.h"

/* func_801D0444 */
#include "overlays/plchar/shared/PlChar_ProbeFacingClearance.h"

/* func_801D05A8 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801D05EC */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
