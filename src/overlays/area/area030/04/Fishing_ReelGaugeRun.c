#include "area030_04.h"

/* Reads byte 0x01 of the scratchpad work object pointed at by the
 * non-volatile pointer cell at 0x1F800044, then calls the handler stored at
 * that index in the g_FishingReelGaugeStepRoutines dispatch table. */
/* func_801D2BF0 */
MATCH void Fishing_ReelGaugeRun(void) {
    Callback handler;

    handler = g_FishingReelGaugeStepRoutines[SELF(Actor)->header.mode];
    handler();
}
