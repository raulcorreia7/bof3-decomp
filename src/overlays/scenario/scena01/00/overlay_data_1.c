#include "scena01_00.h"

/* D_801FE26C */
Callback g_SceneModeTasks[5] ALIGNED(4)          = {(Callback)Scene_InitDragonBeam, (Callback)Scene_BrightenDragonBeam,
                                                    (Callback)Scene_HoldDragonBeam, (Callback)Scene_FadeDragonBeam,
                                                    (Callback)Scene_ClearDragonBeam};
/* D_801FE280 */
u8       g_ScenePartySeedIds[8] ALIGNED(4)       = {0x1C, 0x00, 0x00, 0x1C, 0x30, 0x00, 0x00, 0x00};
/* D_801FE288 */
ScenarioHandlers g_Scenario01Handlers ALIGNED(4) = {
    Scene_RunFrame,       (void (*)(void*))Scene_DispatchWoodsActor, Scene_StartPositionEvent, Scene_CheckNever,
    Scene_CheckWoodsCell,
};
