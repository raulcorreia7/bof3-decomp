#include "scena10_00.h"

/* D_801FE80C */
Callback g_SceneEntityDispatch[5] = {Scene_PartsWindowsStart, Scene_PartsWindowsGrow, Scene_PartsWindowsShow,
                                     Scene_PartsWindowsShrink, Scene_ClearActor};

/* D_801FE820 */
Callback g_SceneActorModeHandlers[4] = {Scene_PartsBoardStart, Scene_PartsBoardSelect, Scene_PartsBoardShow,
                                        Scene_ClearActor};
