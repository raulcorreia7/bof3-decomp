#include "scena12_00.h"

SceneActorCallback g_SceneActorDispatch[15] ALIGNED(4) = {(SceneActorCallback)Scene_ModeIdle_801FC5B4, (SceneActorCallback)Scene_ModeIdle_801FC5BC, (SceneActorCallback)Scene_ModeIdle_801FC5C4,
                                                          (SceneActorCallback)Scene_ModeIdle_801FC5CC, (SceneActorCallback)Scene_ModeIdle_801FC5D4, (SceneActorCallback)Scene_ModeIdle_801FC5DC,
                                                          (SceneActorCallback)Scene_BeginShipEvent,    (SceneActorCallback)Scene_ModeIdle_801FC630, (SceneActorCallback)Scene_ModeIdle_801FC638,
                                                          (SceneActorCallback)Scene_BeginShipBoarding, (SceneActorCallback)Scene_CheckBoostCount,   (SceneActorCallback)Scene_ShowBoostCounter,
                                                          (SceneActorCallback)Scene_BeginCabinRest,    (SceneActorCallback)Scene_BeginCabinTalk,    (SceneActorCallback)Scene_BeginShipTalk};
u8                 g_SceneTriggerCells[20] ALIGNED(4)  = {0x88, 0x09, 0x59, 0x87, 0x02, 0x88, 0x09, 0x5A, 0x87, 0x02, 0x88, 0x09, 0x5B, 0x87, 0x02, 0xBC, 0x0F, 0x3B, 0x01, 0x02};
s8 (*g_SceneTriggerHandlers[19])(void)
    ALIGNED(4) = {(s8 (*)(void))Scene_CheckBoostConsole, (s8 (*)(void))Scene_CheckBoostConsole, (s8 (*)(void))Scene_CheckBoostConsole, (s8 (*)(void))Scene_ToggleShipSwitch,
                  (s8 (*)(void))Scene_JoinAdultNinaMomo, (s8 (*)(void))Scene_JoinAdultNina,     (s8 (*)(void))Scene_JoinMomo,          (s8 (*)(void))Scene_JoinAdultNinaMomo_801FCEB4,
                  (s8 (*)(void))Scene_JoinMomoWithGarr,  (s8 (*)(void))Scene_JoinMomo_801FCF44, (s8 (*)(void))Scene_JoinMomoPeco,      (s8 (*)(void))Scene_JoinPeco,
                  (s8 (*)(void))Scene_JoinReiGarr,       (s8 (*)(void))Party_JoinGarrMomo,      (s8 (*)(void))Scene_RemoveRei,         (s8 (*)(void))Scene_RemoveGarr,
                  (s8 (*)(void))Scene_RemovePeco,        (s8 (*)(void))Scene_RemoveMomo,        (s8 (*)(void))Scene_RemoveAdultNina};
