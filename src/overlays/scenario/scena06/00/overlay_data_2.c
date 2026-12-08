#include "scena06_00.h"

SceneActorCallback    g_SceneActorDispatch[14] ALIGNED(4) = {(SceneActorCallback)Scene_ModeIdle_801FCE10, (SceneActorCallback)Scene_WyndiaCastleBegin, (SceneActorCallback)Scene_BeginWyndiaCourt,
                                                             (SceneActorCallback)Scene_BeginCourtWalk,    (SceneActorCallback)Scene_BeginCourtLook,    (SceneActorCallback)Scene_MarkDockVisited,
                                                             (SceneActorCallback)Scene_BeginDockArrival,  (SceneActorCallback)Scene_BeginDockWarn,     (SceneActorCallback)Scene_BeginShisuDock,
                                                             (SceneActorCallback)Scene_BeginDockPay,      (SceneActorCallback)Scene_BeginBeydReward,   (SceneActorCallback)Scene_BeginLighthouseTalk,
                                                             (SceneActorCallback)Scene_BeginWeaponLoot,   (SceneActorCallback)Scene_BeginArmorLoot};
u8                    g_SceneBeydStats[8] ALIGNED(4)      = {0x32, 0x32, 0x1E, 0x18, 0x00, 0x0C, 0x00, 0x00};
ActorMovementCallback g_SceneJumpCallbacks[3] ALIGNED(4)  = {(ActorMovementCallback)Scene_InitJumpMove, (ActorMovementCallback)Scene_FlyJumpMove, (ActorMovementCallback)Scene_LandJumpMove};
u8                    g_SceneRhapalaCells[20] ALIGNED(4)  = {0x4D, 0x5D, 0x34, 0x01, 0x02, 0x4D, 0x5E, 0x34, 0x01, 0x02, 0x4D, 0x5D, 0x2E, 0x01, 0x02, 0x4D, 0x74, 0x06, 0x01, 0x02};
s8 (*g_SceneRhapalaHooks[22])(void) ALIGNED(4)            = {
    (s8 (*)(void))Scene_CheckFlameChrysm, (s8 (*)(void))Scene_ModeIdle_801FDE2C, (s8 (*)(void))Scene_TriggerGenerator,  (s8 (*)(void))Scene_TriggerBeacon, (s8 (*)(void))Party_LoadRyuMomo,
    (s8 (*)(void))Party_LoadMomo,         (s8 (*)(void))Party_LoadNinaYoung,     (s8 (*)(void))Party_LoadNinaMomo,      (s8 (*)(void))Party_JoinMomo,      (s8 (*)(void))Party_JoinPeco,
    (s8 (*)(void))Scene_JoinNina,         (s8 (*)(void))Party_LoadGarr,          (s8 (*)(void))Scene_JoinNina_801FE1D4, (s8 (*)(void))Party_LoadNinaGarr,  (s8 (*)(void))Scene_RemoveRyuGarr,
    (s8 (*)(void))Scene_RemoveRyuMomo,    (s8 (*)(void))Scene_RemoveRyuPeco,     (s8 (*)(void))Scene_RemoveGarr,        (s8 (*)(void))Scene_RemovePeco,    (s8 (*)(void))Scene_RemovePecoGarr,
    (s8 (*)(void))Scene_RemoveMomo,       (s8 (*)(void))Scene_RemoveMomoPeco};
u8 g_SceneSavedPartySize ALIGNED(4)                            = 0x00;
static u8                s_gap_801FE4E8[4]                     = {0x00, 0x00, 0x00, 0x00};
u8                       g_SceneSavedBattleOrder[8] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
