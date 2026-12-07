/* plp267: advance script. */
#include "plp267_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/Char_RunFacingProbe.inc.c"

/* func_801D0268 */
MATCH void PlChar_RunFacingInteract(void) {
    CHAR_RUN_FACING_PROBE()
}

#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"
