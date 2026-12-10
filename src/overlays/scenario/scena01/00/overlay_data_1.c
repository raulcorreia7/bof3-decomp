#include "scena01_00.h"

/* D_801FE26C */
GuestCallback g_SceneModeTasks[5] ALIGNED(4) = {GUEST_CELL(Scene_InitDragonBeam), GUEST_CELL(Scene_BrightenDragonBeam),
                                                GUEST_CELL(Scene_HoldDragonBeam), GUEST_CELL(Scene_FadeDragonBeam),
                                                GUEST_CELL(Scene_ClearDragonBeam)};
/* D_801FE280 */
u8            g_ScenePartySeedIds[8] ALIGNED(4)  = {0x1C, 0x00, 0x00, 0x1C, 0x30, 0x00, 0x00, 0x00};
/* D_801FE288 */
ScenarioHandlers g_Scenario01Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchWoodsActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_StartPositionEvent),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckNever),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckWoodsCell),
};
