#include "scena06_00.h"

/* D_801FE42C */
SceneActorCallback g_SceneActorDispatch[14] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_ModeIdle_801FCE10,
                                                          (SceneActorCallback)(void (*)(void))Scene_WyndiaCastleBegin,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginWyndiaCourt,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCourtWalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCourtLook,
                                                          (SceneActorCallback)(void (*)(void))Scene_MarkDockVisited,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockArrival,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockWarn,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShisuDock,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockPay,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginBeydReward,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginLighthouseTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginWeaponLoot,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginArmorLoot};
/* D_801FE464 */
u8                 g_SceneBeydStats[8] ALIGNED(4)      = {0x32, 0x32, 0x1E, 0x18, 0x00, 0x0C, 0x00, 0x00};
/* D_801FE46C */
ActorMovementCallback g_SceneJumpCallbacks[3] ALIGNED(4) = {(ActorMovementCallback)(void (*)(void))Scene_InitJumpMove,
                                                            (ActorMovementCallback)(void (*)(void))Scene_FlyJumpMove,
                                                            (ActorMovementCallback)(void (*)(void))Scene_LandJumpMove};
/* D_801FE478 */
u8                    g_SceneRhapalaCells[20] ALIGNED(4) = {0x4D, 0x5D, 0x34, 0x01, 0x02, 0x4D, 0x5E, 0x34, 0x01, 0x02,
                                                            0x4D, 0x5D, 0x2E, 0x01, 0x02, 0x4D, 0x74, 0x06, 0x01, 0x02};
s8 (*g_SceneRhapalaHooks[22])(void) ALIGNED(4)           = {
    (s8 (*)(void))(void (*)(void))Scene_CheckFlameChrysm,  (s8 (*)(void))(void (*)(void))Scene_ModeIdle_801FDE2C,
    (s8 (*)(void))(void (*)(void))Scene_TriggerGenerator,  (s8 (*)(void))(void (*)(void))Scene_TriggerBeacon,
    (s8 (*)(void))(void (*)(void))Party_LoadRyuMomo,       (s8 (*)(void))(void (*)(void))Party_LoadMomo,
    (s8 (*)(void))(void (*)(void))Party_LoadNinaYoung,     (s8 (*)(void))(void (*)(void))Party_LoadNinaMomo,
    (s8 (*)(void))(void (*)(void))Party_JoinMomo,          (s8 (*)(void))(void (*)(void))Party_JoinPeco,
    (s8 (*)(void))(void (*)(void))Scene_JoinNina,          (s8 (*)(void))(void (*)(void))Party_LoadGarr,
    (s8 (*)(void))(void (*)(void))Scene_JoinNina_801FE1D4, (s8 (*)(void))(void (*)(void))Party_LoadNinaGarr,
    (s8 (*)(void))(void (*)(void))Scene_RemoveRyuGarr,     (s8 (*)(void))(void (*)(void))Scene_RemoveRyuMomo,
    (s8 (*)(void))(void (*)(void))Scene_RemoveRyuPeco,     (s8 (*)(void))(void (*)(void))Scene_RemoveGarr,
    (s8 (*)(void))(void (*)(void))Scene_RemovePeco,        (s8 (*)(void))(void (*)(void))Scene_RemovePecoGarr,
    (s8 (*)(void))(void (*)(void))Scene_RemoveMomo,        (s8 (*)(void))(void (*)(void))Scene_RemoveMomoPeco};
/* D_801FE4E4 */
u8 g_SceneSavedPartySize ALIGNED(4)                            = 0x00;
static u8                s_gap_801FE4E8[4]                     = {0x00, 0x00, 0x00, 0x00};
/* D_801FE4EC */
u8                       g_SceneSavedBattleOrder[8] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
