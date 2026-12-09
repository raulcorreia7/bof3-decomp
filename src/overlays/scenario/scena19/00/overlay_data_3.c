#include "scena19_00.h"

/* D_801F6DDC */
GuestCallback  g_SceneStateHandlers[1] ALIGNED(4) = {GUEST_CELL(func_801F6CA4)};
/* D_801F6DE0 */
SceneActorCell g_SceneActorDispatch[1] ALIGNED(4) = {
    GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801F6D50),
};

/* D_801F6DE4 */
GuestCallback g_Scenario19RunHandlers[1] = {
    GUEST_CELL(Scene_SetPartyRyuYoungTeepoRei),
};

/* D_801F6DE8 */
GuestCallback g_Scenario19DispatchHandlers[1] = {
    GUEST_CELL(Scene_ModeIdle_801F6DB4),
};
