#include "scena19_00.h"

/* D_801F6DDC */
Callback           g_SceneStateHandlers[1] ALIGNED(4) = {(Callback)func_801F6CA4};
/* D_801F6DE0 */
SceneActorCallback g_SceneActorDispatch[3] ALIGNED(4) = {(SceneActorCallback)Scene_ModeIdle_801F6D50,
                                                         (SceneActorCallback)Scene_SetPartyRyuYoungTeepoRei,
                                                         (SceneActorCallback)Scene_ModeIdle_801F6DB4};
