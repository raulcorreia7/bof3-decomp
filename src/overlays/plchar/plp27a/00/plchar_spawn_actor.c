/* plp27a: spawn actor. */
#include "plp27a_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.h"
#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.h"

#include "overlays/plchar/shared/PlChar_CheckFacingCell.h"

/* func_801CF858 */
MATCH static void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

MATCH static void func_801CF868(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF878 */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeHandlers[SELF(Actor)->script_section]();
}

/* func_801CF8BC */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeHandlers[SELF(Actor)->script_section]();
}
