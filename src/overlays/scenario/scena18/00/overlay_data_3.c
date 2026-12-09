#include "scena18_00.h"

/* D_801F6D78 */
GuestCallback  g_SceneStateHandlers[1] ALIGNED(4) = {GUEST_CELL(Scene_ModeIdle)};
/* D_801F6D7C */
SceneActorCell g_SceneActorDispatch[1] ALIGNED(4) = {
    GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801F6CEC),
};

/* D_801F6D80 */
GuestCallback g_Scenario18RunHandlers[1] = {
    GUEST_CELL(Scene_SetPartyRyuYoungTeepoRei),
};

/* D_801F6D84 */
GuestCallback g_Scenario18DispatchHandlers[1] = {
    GUEST_CELL(Scene_ModeIdle_801F6D50),
};
