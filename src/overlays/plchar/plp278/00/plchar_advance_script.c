/* plp278: advance script. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

/* func_801CF1C0 */
MATCH void PlChar_RunFacingInteract(void) {
    PLCHAR_RUN_FACING_CHECK()
}

#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"
