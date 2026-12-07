/* plp27a: advance script. */
#include "plp27a_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

#include "overlays/plchar/shared/Char_RunFacingProbe.inc.c"

/* func_801CF1C0 */
MATCH void PlChar_RunFacingInteract(void) {
    CHAR_RUN_FACING_PROBE()
}

#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"
