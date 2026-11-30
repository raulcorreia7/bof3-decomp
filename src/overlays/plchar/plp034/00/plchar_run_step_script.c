/* plp034: run step script. */
#include "plp034_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.h"

MATCH static void func_801D025C(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801D026C */
MATCH static void PlChar_RunCharacterRouteMode(void) {
    g_PlCharRouteModeRoutines[SELF(Actor)->unk_2C]();
}

/* func_801D02B0 */
MATCH static void PlChar_RunCharacterMode(void) {
    g_PlCharCharacterModeRoutines[SELF(Actor)->unk_2C]();
}
