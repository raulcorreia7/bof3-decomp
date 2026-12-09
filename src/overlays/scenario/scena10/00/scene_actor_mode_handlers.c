#include "scena10_00.h"

/* D_801FE80C */
GuestCallback g_SceneEntityDispatch[5] = {GUEST_CELL(Scene_PartsWindowsStart), GUEST_CELL(Scene_PartsWindowsGrow),
                                          GUEST_CELL(Scene_PartsWindowsShow), GUEST_CELL(Scene_PartsWindowsShrink),
                                          GUEST_CELL(Scene_ClearActor)};

/* D_801FE820 */
GuestCallback g_SceneActorModeHandlers[4] = {GUEST_CELL(Scene_PartsBoardStart), GUEST_CELL(Scene_PartsBoardSelect),
                                             GUEST_CELL(Scene_PartsBoardShow), GUEST_CELL(Scene_ClearActor)};
