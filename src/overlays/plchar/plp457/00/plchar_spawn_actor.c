/* plp457: plchar spawn actor. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_ProbeFacingCell.h"

/* func_801CF878 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeRoutines[SELF(Actor)->unk_2C]();
}

/* func_801CF8BC */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeRoutines[SELF(Actor)->unk_2C]();
}
