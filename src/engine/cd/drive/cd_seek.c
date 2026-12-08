#include "engine/slus/slus.h"

/* Seeks the CD reader and flags completion. */
/* func_80162E18 */
MATCH void CD_Seek(void) {
    u16* counter;

    counter = &g_EmiStream.seek_retries;
    if (*counter != 0) {
        *counter -= 1;
        return;
    }
    /* Param is D_80146778 (CdlLOC; see EMI_ArchiveStart.c); object form regresses bytes. */
    if (CdSeekP(FAKE_PSX_EXPR((void*)(counter + 0x173), &g_EmiSeekTarget)) != 0) {
        g_EmiStream.cd_state = CD_STATE_SEEK_WAIT;
    }
}
