/* Reads the byte at offset 0x03 of the scratchpad work object
 * pointed at by the non-volatile pointer cell at 0x1F800044, then calls the
 * handler stored at that index in the g_FishingEntryStepRoutines dispatch table. */

#include "area030_04.h"

/* func_801D9B58 */
MATCH void Fishing_EntryRun(void) {
    Callback handler = g_FishingEntryStepRoutines[SELF(Actor)->unk_03];
    handler();
}
