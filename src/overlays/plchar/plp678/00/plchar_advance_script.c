/* plp678: advance script. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.inc.c"

/* func_801CFA70 */
MATCH void PlChar_RunFacingInteract(void) {
    CHAR_RUN_FACING_PROBE()
}

#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"
