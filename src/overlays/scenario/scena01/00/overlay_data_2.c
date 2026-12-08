#include "scena01_00.h"

Callback           g_SceneStateHandlers[24] ALIGNED(4)      = {(Callback)Scene_ModeIdle,          (Callback)Scene_RunWoodsArrival,   (Callback)Scene_RunWakingCabin,
                                                               (Callback)Scene_RunYraallAmbush,   (Callback)Scene_ModeIdle_801F986C, (Callback)Scene_BunyanPlateRun,
                                                               (Callback)Scene_RunBunyanRaid,     (Callback)Scene_ModeIdle_801FA244, (Callback)Scene_RooftopConfrontationRun,
                                                               (Callback)Scene_RunNueHunt,        (Callback)Scene_RunNueExit,        (Callback)Scene_RunMcneilArrival,
                                                               (Callback)Scene_RunCabinMorning,   (Callback)Scene_McneilRun,         (Callback)Scene_RunManorDeparture,
                                                               (Callback)Scene_RunFarmRest,       (Callback)Scene_ModeIdle_801FC890, (Callback)Scene_RunHouseRest,
                                                               (Callback)Scene_RunCubsScene,      (Callback)Scene_ModeIdle_801FCCF4, (Callback)Scene_ShowHouseWarning,
                                                               (Callback)Scene_ShowBunyanWarning, (Callback)Scene_ShowWoodsWarning,  (Callback)Scene_RunCabinRest};
SceneActorCallback g_SceneWoodsActorHandlers[18] ALIGNED(4) = {(SceneActorCallback)Scene_ModeIdle_801FD484, (SceneActorCallback)Scene_BeginCubsScene,      (SceneActorCallback)Scene_BeginCabinRest,
                                                               (SceneActorCallback)Scene_BeginNightRest,    (SceneActorCallback)Scene_BeginCabinShop,      (SceneActorCallback)Scene_BeginHouseShop,
                                                               (SceneActorCallback)Scene_StartMcneilTalk,   (SceneActorCallback)Scene_PromptMcneilTalk,    (SceneActorCallback)Scene_StartGuardTalk,
                                                               (SceneActorCallback)Scene_ResumeGuardTalk,   (SceneActorCallback)Scene_SelectConfirmChoice, (SceneActorCallback)Scene_SelectSecondChoice,
                                                               (SceneActorCallback)Scene_SelectThirdChoice, (SceneActorCallback)Scene_SelectFourthChoice,  (SceneActorCallback)Scene_EnterInnerCave,
                                                               (SceneActorCallback)Scene_BeginHouseRest,    (SceneActorCallback)Scene_BeginShopRest,       (SceneActorCallback)Scene_DepartToFarm};
u8                 g_SceneWoodsCellTriggers[12] ALIGNED(4)  = {0x08, 0x32, 0x16, 0x07, 0x02, 0x08, 0x32, 0x16, 0x07, 0x02, 0x00, 0x00};
s8 (*g_SceneWoodsCellHandlers[6])(void) ALIGNED(4)          = {(s8 (*)(void))Scene_BunyanPlateBegin,    (s8 (*)(void))Scene_BunyanPlateBegin, (s8 (*)(void))Scene_InitOpeningParty,
                                                               (s8 (*)(void))Scene_SetPartyRyuTeepoRei, (s8 (*)(void))Party_JoinRei,          (s8 (*)(void))Scene_RemoveRei};
