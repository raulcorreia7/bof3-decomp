#include "engine/slus/slus.h"

/* Selects the CD-read dispatch mode from the latched sync status. */
/* func_80162F88 */
MATCH void CD_OnPause(void) {
    if (g_EmiStream.cd_sync_status < 0) {
        g_EmiStream.cd_state = CD_STATE_PAUSE;
        return;
    }
    g_EmiStream.cd_state = CD_STATE_IDLE_END;
    if (g_EmiStream.pause_flags & 0x1) {
        g_EmiStream.cd_state = CD_STATE_SET_SPEED;
        return;
    }
    if (g_EmiStream.pause_flags & 0x2) {
        CdReadyCallback(NULL);
        g_EmiStream.state = 2;
    }
}
