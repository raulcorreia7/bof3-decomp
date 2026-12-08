#include "scena18_00.h"

Callback           g_SceneStateHandlers[1] ALIGNED(4) = {(Callback)Scene_ModeIdle};
SceneActorCallback g_SceneActorDispatch[3] ALIGNED(4) = {(SceneActorCallback)Scene_ModeIdle_801F6CEC, (SceneActorCallback)Scene_SetPartyRyuYoungTeepoRei, (SceneActorCallback)Scene_ModeIdle_801F6D50};
