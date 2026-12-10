#include "scena06_00.h"

/* D_801FE42C */
SceneActorCell    g_SceneActorDispatch[14] ALIGNED(4) = {GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FCE10),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_WyndiaCastleBegin),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginWyndiaCourt),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginCourtWalk),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginCourtLook),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_MarkDockVisited),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginDockArrival),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginDockWarn),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginShisuDock),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginDockPay),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginBeydReward),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginLighthouseTalk),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginWeaponLoot),
                                                         GUEST_CELL_AS(SceneActorCallback, Scene_BeginArmorLoot)};
/* D_801FE464 */
u8                g_SceneBeydStats[8] ALIGNED(4)      = {0x32, 0x32, 0x1E, 0x18, 0x00, 0x0C, 0x00, 0x00};
/* D_801FE46C */
ActorMovementCell g_SceneJumpCallbacks[3] ALIGNED(4)  = {GUEST_CELL_AS(ActorMovementCallback, Scene_InitJumpMove),
                                                         GUEST_CELL_AS(ActorMovementCallback, Scene_FlyJumpMove),
                                                         GUEST_CELL_AS(ActorMovementCallback, Scene_LandJumpMove)};
/* D_801FE478 */
u8                g_SceneRhapalaCells[20] ALIGNED(4)  = {0x4D, 0x5D, 0x34, 0x01, 0x02, 0x4D, 0x5E, 0x34, 0x01, 0x02,
                                                         0x4D, 0x5D, 0x2E, 0x01, 0x02, 0x4D, 0x74, 0x06, 0x01, 0x02};
/* D_801FE48C */
SceneTriggerCell  g_SceneRhapalaHooks[4] ALIGNED(4)   = {
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckFlameChrysm),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ModeIdle_801FDE2C),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_TriggerGenerator),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_TriggerBeacon),
};

/* D_801FE49C */
GuestCallback g_Scenario06RunHandlers[10] = {
    GUEST_CELL(Party_LoadRyuMomo),  GUEST_CELL(Party_LoadMomo), GUEST_CELL(Party_LoadNinaYoung),
    GUEST_CELL(Party_LoadNinaMomo), GUEST_CELL(Party_JoinMomo), GUEST_CELL(Party_JoinPeco),
    GUEST_CELL(Scene_JoinNina),     GUEST_CELL(Party_LoadGarr), GUEST_CELL(Scene_JoinNina_801FE1D4),
    GUEST_CELL(Party_LoadNinaGarr),
};

/* D_801FE4C4 */
GuestCallback g_Scenario06DispatchHandlers[8] = {
    GUEST_CELL(Scene_RemoveRyuGarr), GUEST_CELL(Scene_RemoveRyuMomo),  GUEST_CELL(Scene_RemoveRyuPeco),
    GUEST_CELL(Scene_RemoveGarr),    GUEST_CELL(Scene_RemovePeco),     GUEST_CELL(Scene_RemovePecoGarr),
    GUEST_CELL(Scene_RemoveMomo),    GUEST_CELL(Scene_RemoveMomoPeco),
};
/* D_801FE4E4 */
u8 g_SceneSavedPartySize ALIGNED(4)                            = 0x00;
static u8                s_gap_801FE4E8[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FE4EC */
u8                       g_SceneSavedBattleOrder[8] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
