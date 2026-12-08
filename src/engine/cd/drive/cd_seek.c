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
    if (CdSeekP(&g_EmiStream.seek_target) != 0) {
        g_EmiStream.cd_state = CD_STATE_SEEK_WAIT;
    }
}
