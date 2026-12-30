#include "engine/slus/slus.h"
#include "platform/emi.h"

/* Snapshots the target-local EMI callback table and invokes the callback selected by the current loader mode. */
/* func_80162D18 */
MATCH void CD_Update(void) {
    Callback callbacks[CD_STATE_COUNT];

    Fix_RequireEmi(InBounds(g_EmiStream.cd_state, CD_STATE_COUNT), 1);
    memcpy(callbacks, g_CDStateHandlers, sizeof(callbacks));
    SYS_DISPATCH_CHECKED(callbacks, CD_STATE_COUNT, g_EmiStream.cd_state);
}

/* Returns without observable side effects. */
/* func_80162D9C */
MATCH void CD_Idle(void) {
}

/* Syncs the CD reader, sets double-speed mode, and latches ready state 2 when both commands succeed. */
/* func_80162DA4 */
MATCH void CD_SetSpeed(void) {
    u8  param[CD_SYNC_RESULT_SIZE];
    u8* result;

    result   = g_EmiStream.sync_result;
    param[0] = CdlModeSpeed | CdlModeSize1;
    if (CdSync(1, result) == CdlNoIntr) {
        return;
    }
    if (CdControl(CdlSetmode, param, result) == 0) {
        return;
    }
    g_EmiStream.seek_retries   = 2;
    g_EmiStream.cd_sync_status = 0;
    g_EmiStream.cd_state       = CD_STATE_SEEK;
}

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

/* Latches the loader status, selecting the error status when the recorded state is negative. */
/* func_80162E70 */
MATCH void CD_OnSeek(void) {
    s32 state;

    state = g_EmiStream.cd_sync_status;
    if (state < 0) {
        state = CD_STATE_SET_SPEED;
    } else {
        state = CD_STATE_READ;
    }
    g_EmiStream.cd_state = state;
}

/* Syncs the CD reader, retries the pending read, and latches progress on success. */
/* func_80162E98 */
MATCH void CD_Read(void) {
    u8* result;

    result = g_EmiStream.sync_result;
    if (CdSync(1, result) != CdlNoIntr) {
        g_EmiStream.cd_sync_status = 0;
        if (CdControl(CdlReadN, (u8*)&g_EmiStream.seek_target, NULL) != 0) {
            g_EmiStream.cd_state = CD_STATE_READ_WAIT;
            g_EmiStream.state    = 1;
        }
    }
}

/* Selects the CD-read completion mode from the latched sync status and clears the retry flag on failure. */
/* func_80162F04 */
MATCH void CD_OnRead(void) {
    u8 mode;

    if (g_EmiStream.cd_sync_status < 0) {
        g_EmiStream.state = 0;
        mode              = CD_STATE_READ;
    } else {
        mode = CD_STATE_IDLE_END;
    }
    g_EmiStream.cd_state = mode;
}

/* Pauses the CD reader and flags completion. */
/* func_80162F34 */
MATCH void CD_Pause(void) {
    if (CdSync(1, g_EmiStream.sync_result) != CdlNoIntr) {
        g_EmiStream.cd_sync_status = 0;
        if (CdPause() != 0) {
            g_EmiStream.cd_state = CD_STATE_PAUSE_WAIT;
        }
    }
}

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
