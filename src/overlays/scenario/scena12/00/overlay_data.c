#include "scena12_00.h"

/* D_801FD1EC */
SceneActorCell   g_SceneActorDispatch[15] ALIGNED(4)  = {GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC5B4),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC5BC),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC5C4),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC5CC),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC5D4),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC5DC),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginShipEvent),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC630),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC638),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginShipBoarding),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_CheckBoostCount),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_ShowBoostCounter),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginCabinRest),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginCabinTalk),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginShipTalk)};
/* D_801FD228 */
u8               g_SceneTriggerCells[20] ALIGNED(4)   = {0x88, 0x09, 0x59, 0x87, 0x02, 0x88, 0x09, 0x5A, 0x87, 0x02,
                                                         0x88, 0x09, 0x5B, 0x87, 0x02, 0xBC, 0x0F, 0x3B, 0x01, 0x02};
/* D_801FD23C */
SceneTriggerCell g_SceneTriggerHandlers[4] ALIGNED(4) = {
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckBoostConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckBoostConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckBoostConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ToggleShipSwitch),
};

/* D_801FD24C */
GuestCallback g_Scenario12RunHandlers[10] = {
    GUEST_CELL(Scene_JoinAdultNinaMomo), GUEST_CELL(Scene_JoinAdultNina),
    GUEST_CELL(Scene_JoinMomo),          GUEST_CELL(Scene_JoinAdultNinaMomo_801FCEB4),
    GUEST_CELL(Scene_JoinMomoWithGarr),  GUEST_CELL(Scene_JoinMomo_801FCF44),
    GUEST_CELL(Scene_JoinMomoPeco),      GUEST_CELL(Scene_JoinPeco),
    GUEST_CELL(Scene_JoinReiGarr),       GUEST_CELL(Party_JoinGarrMomo),
};

/* D_801FD274 */
GuestCallback g_Scenario12DispatchHandlers[5] = {
    GUEST_CELL(Scene_RemoveRei),  GUEST_CELL(Scene_RemoveGarr),      GUEST_CELL(Scene_RemovePeco),
    GUEST_CELL(Scene_RemoveMomo), GUEST_CELL(Scene_RemoveAdultNina),
};
