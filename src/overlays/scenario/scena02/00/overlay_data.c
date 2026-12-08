#include "scena02_00.h"

/* D_801FE26C */
u8       g_PartySlotSelection[12] ALIGNED(4)     = {0x1C, 0x00, 0x00, 0x1C, 0x30, 0x00, 0x00, 0x00, 0x9C, 0x71, 0x1F, 0x80};
Callback D_801FE278[3] ALIGNED(4)                = {(Callback)Scene_DispatchManorActor, (Callback)Scene_CheckManorStep, (Callback)Scene_CheckNever};
u8       D_801FE284[4] ALIGNED(4)                = {0x00, 0x00, 0x00, 0x00};
/* D_801FE288 */
Callback g_SceneManorFrameHandlers[3] ALIGNED(4) = {(Callback)Scene_InitManorChapter, (Callback)Scene_ModeEnterArea, (Callback)Scene_ModeRun};
/* D_801FE294 */
Callback g_SceneStateHandlers[28] ALIGNED(4)     = {(Callback)Scene_CheckCourtyardGuards, (Callback)Scene_ModeIdle,          (Callback)Scene_RunManorApproach,    (Callback)Scene_ModeIdle_801F8068,
                                                    (Callback)Scene_RunWallInfiltration,  (Callback)Scene_ShowManorBoundary, (Callback)Scene_RunCourtyardRetreat, (Callback)Scene_RunGuardCapture,
                                                    (Callback)Scene_RunCourtyardGate,     (Callback)Scene_RunManorEntry,     (Callback)Scene_RunHallAmbush,       (Callback)Scene_CedarWoodsHouseRun,
                                                    (Callback)Scene_RunManorFight,        (Callback)Scene_RunGalleryFight,   (Callback)Scene_RunUpperFight,       (Callback)Scene_ManorCutsceneRun,
                                                    (Callback)Scene_ManorRoofRun,         (Callback)Scene_RunMcneilHeist,    (Callback)Scene_RunFarmReturn,       (Callback)Scene_RunCabinAttack,
                                                    (Callback)Scene_ModeIdle_801FB0E8,    (Callback)Scene_RunBunyanRecovery, (Callback)Scene_ModeIdle_801FB2F8,   (Callback)Scene_GrantManorZenny,
                                                    (Callback)Scene_RunGuardBribe,        (Callback)Scene_RunWalletEvent,    (Callback)Scene_RunManorAlarm,       (Callback)Scene_RunManorRest};
/* D_801FE304 */
SceneActorCallback g_SceneManorActorHandlers[30] ALIGNED(4) = {
    (SceneActorCallback)Scene_ModeIdle_801FD0C4, (SceneActorCallback)Scene_BeginManorShop,     (SceneActorCallback)Scene_BeginWoodsShop,     (SceneActorCallback)Scene_ModeIdle_801FD15C,
    (SceneActorCallback)Scene_BeginWallClimb,    (SceneActorCallback)Scene_BeginSideClimb,     (SceneActorCallback)Scene_FlagFirstSwitch,    (SceneActorCallback)Scene_FlagSecondSwitch,
    (SceneActorCallback)Scene_MarkGuardSignal,   (SceneActorCallback)Scene_MarkManorHall,      (SceneActorCallback)Scene_MarkManorVault,     (SceneActorCallback)Scene_BeginGuardCapture,
    (SceneActorCallback)Scene_BeginWoodsRest,    (SceneActorCallback)Scene_BeginWoodsSleep,    (SceneActorCallback)Scene_EnterCourtyardGate, (SceneActorCallback)Scene_ManorCutsceneBegin,
    (SceneActorCallback)Scene_OpenRoofHatch,     (SceneActorCallback)Scene_BeginFarmReturn,    (SceneActorCallback)Scene_ModeIdle_801FD4E4,  (SceneActorCallback)Scene_BeginManorCamp,
    (SceneActorCallback)Scene_OpenManorShop,     (SceneActorCallback)Scene_BeginManorZenny,    (SceneActorCallback)Scene_ReturnManorWallet,  (SceneActorCallback)Scene_TakeManorWallet,
    (SceneActorCallback)Scene_MarkAlarmCleared,  (SceneActorCallback)Scene_DistractManorGuard, (SceneActorCallback)Scene_BeginManorRest,     (SceneActorCallback)Party_JoinRei,
    (SceneActorCallback)Scene_RemoveRei,         (SceneActorCallback)Scene_RemoveReiTeepo};
