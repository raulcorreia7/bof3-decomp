#include "area098_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F37D0 */
MATCH void Area_DeisBurstRun(void) {
    SYS_DISPATCH_BYTE(D_801F5F88, SELF(Actor)->header.mode);
}
