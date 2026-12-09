#include "scena17_00.h"

/* D_801F9DBC */
GuestCallback g_SceneSaveMenuStepHandlers[3] = {
    GUEST_CELL(Scene_EnterSaveMenu),
    GUEST_CELL(Scene_UpdateSaveMenu),
    GUEST_CELL(Scene_ExitToTitle),
};

/* D_801F9DC8 */
GuestCallback g_Scenario17RunHandlers[1] = {
    GUEST_CELL(Scene_SetPartyRyuYoungTeepoRei),
};

/* D_801F9DCC */
GuestCallback g_Scenario17DispatchHandlers[1] = {
    GUEST_CELL(Scene_ModeIdle_801F9720),
};
