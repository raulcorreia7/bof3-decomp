/* plp247: plchar spawn actor. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CFA74 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->unk_2C]();
}

/* func_801CFAB8 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->unk_2C]();
}
