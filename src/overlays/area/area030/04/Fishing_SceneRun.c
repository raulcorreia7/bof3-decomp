/* Reads the byte at offset 0x02 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingSceneModeRoutines dispatch table. */

#include "area030_04.h"

/* func_801D9B14 */
MATCH void Fishing_SceneRun(void) {
    Callback handler = g_FishingSceneModeRoutines[SELF(Actor)->header.step];
    handler();
}
