/* plp467: plchar spawn actor. */
#include "plp467_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801D0324 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801D0368 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
