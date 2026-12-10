#include "scena01_00.h"

/* D_801FE2A8 */
GuestCallback g_SceneStateHandlers[24] ALIGNED(4) = {
    GUEST_CELL(Scene_ModeIdle),          GUEST_CELL(Scene_RunWoodsArrival),   GUEST_CELL(Scene_RunWakingCabin),
    GUEST_CELL(Scene_RunYraallAmbush),   GUEST_CELL(Scene_ModeIdle_801F986C), GUEST_CELL(Scene_BunyanPlateRun),
    GUEST_CELL(Scene_RunBunyanRaid),     GUEST_CELL(Scene_ModeIdle_801FA244), GUEST_CELL(Scene_RooftopConfrontationRun),
    GUEST_CELL(Scene_RunNueHunt),        GUEST_CELL(Scene_RunNueExit),        GUEST_CELL(Scene_RunMcneilArrival),
    GUEST_CELL(Scene_RunCabinMorning),   GUEST_CELL(Scene_McneilRun),         GUEST_CELL(Scene_RunManorDeparture),
    GUEST_CELL(Scene_RunFarmRest),       GUEST_CELL(Scene_ModeIdle_801FC890), GUEST_CELL(Scene_RunHouseRest),
    GUEST_CELL(Scene_RunCubsScene),      GUEST_CELL(Scene_ModeIdle_801FCCF4), GUEST_CELL(Scene_ShowHouseWarning),
    GUEST_CELL(Scene_ShowBunyanWarning), GUEST_CELL(Scene_ShowWoodsWarning),  GUEST_CELL(Scene_RunCabinRest)};
/* D_801FE308 */
SceneActorCell g_SceneWoodsActorHandlers[18] ALIGNED(4) = {GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FD484),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginCubsScene),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginCabinRest),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginNightRest),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginCabinShop),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginHouseShop),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_StartMcneilTalk),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_PromptMcneilTalk),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_StartGuardTalk),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_ResumeGuardTalk),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_SelectConfirmChoice),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_SelectSecondChoice),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_SelectThirdChoice),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_SelectFourthChoice),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_EnterInnerCave),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginHouseRest),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_BeginShopRest),
                                                           GUEST_CELL_AS(SceneActorCallback, Scene_DepartToFarm)};
/* D_801FE350 */
u8 g_SceneWoodsCellTriggers[12] ALIGNED(4) = {0x08, 0x32, 0x16, 0x07, 0x02, 0x08, 0x32, 0x16, 0x07, 0x02, 0x00, 0x00};
/* D_801FE35C */
SceneTriggerCell g_SceneWoodsCellHandlers[2] ALIGNED(4) = {
    GUEST_CELL_AS(SceneTriggerCallback, Scene_BunyanPlateBegin),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_BunyanPlateBegin),
};

/* D_801FE364 */
GuestCallback g_Scenario01RunHandlers[3] = {
    GUEST_CELL(Scene_InitOpeningParty),
    GUEST_CELL(Scene_SetPartyRyuTeepoRei),
    GUEST_CELL(Party_JoinRei),
};

/* D_801FE370 */
GuestCallback g_Scenario01DispatchHandlers[1] = {
    GUEST_CELL(Scene_RemoveRei),
};
