/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingCastStepRoutines dispatch table. */

#include "area030_04.h"

/* func_801DA5B4 */
MATCH void Fishing_CastRun(void) {
    Callback handler = g_FishingCastStepRoutines[SELF(Actor)->unk_03];
    handler();
}
