#include "engine/slus/slus.h"

/* Snapshots the target-local EMI callback table and invokes the callback selected by the current loader mode. */
/* func_80162D18 */
MATCH void CD_Update(void) {
    Callback callbacks[CD_STATE_COUNT];

    memcpy(callbacks, g_CDStateHandlers, sizeof(callbacks));
    callbacks[g_EmiStream.cd_state]();
}
