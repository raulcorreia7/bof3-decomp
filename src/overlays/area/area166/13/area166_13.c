/* area166: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area166_13.h"

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE_CELL(D_801F3718, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/func_801F2C48.inc.c"

MATCH void func_801F2C48(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(D_801F372C, -256);
}
