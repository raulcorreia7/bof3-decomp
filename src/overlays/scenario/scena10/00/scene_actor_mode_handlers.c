#include "scena10_00.h"

Callback g_SceneEntityDispatch[5] = {Scene_PartsWindowsStart, Scene_PartsWindowsGrow, Scene_PartsWindowsShow, Scene_PartsWindowsShrink, Scene_ClearActor};

Callback g_SceneActorModeHandlers[4] = {Scene_PartsBoardStart, Scene_PartsBoardSelect, Scene_PartsBoardShow, Scene_ClearActor};
