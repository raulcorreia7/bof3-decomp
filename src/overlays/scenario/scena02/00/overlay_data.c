#include "scena02_00.h"

/* D_801FE26C */
u8 g_PartySlotSelection[8] ALIGNED(4)            = {0x1C, 0x00, 0x00, 0x1C, 0x30, 0x00, 0x00, 0x00};
/* D_801FE274 */
ScenarioHandlers g_Scenario02Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchManorActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckManorStep),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckNever),
    0,
};
/* D_801FE288 */
GuestCallback g_SceneManorFrameHandlers[3] ALIGNED(4) = {GUEST_CELL(Scene_InitManorChapter),
                                                         GUEST_CELL(Scene_ModeEnterArea), GUEST_CELL(Scene_ModeRun)};
/* D_801FE294 */
GuestCallback g_SceneStateHandlers[28] ALIGNED(4)     = {
    GUEST_CELL(Scene_CheckCourtyardGuards), GUEST_CELL(Scene_ModeIdle),
    GUEST_CELL(Scene_RunManorApproach),     GUEST_CELL(Scene_ModeIdle_801F8068),
    GUEST_CELL(Scene_RunWallInfiltration),  GUEST_CELL(Scene_ShowManorBoundary),
    GUEST_CELL(Scene_RunCourtyardRetreat),  GUEST_CELL(Scene_RunGuardCapture),
    GUEST_CELL(Scene_RunCourtyardGate),     GUEST_CELL(Scene_RunManorEntry),
    GUEST_CELL(Scene_RunHallAmbush),        GUEST_CELL(Scene_CedarWoodsHouseRun),
    GUEST_CELL(Scene_RunManorFight),        GUEST_CELL(Scene_RunGalleryFight),
    GUEST_CELL(Scene_RunUpperFight),        GUEST_CELL(Scene_ManorCutsceneRun),
    GUEST_CELL(Scene_ManorRoofRun),         GUEST_CELL(Scene_RunMcneilHeist),
    GUEST_CELL(Scene_RunFarmReturn),        GUEST_CELL(Scene_RunCabinAttack),
    GUEST_CELL(Scene_ModeIdle_801FB0E8),    GUEST_CELL(Scene_RunBunyanRecovery),
    GUEST_CELL(Scene_ModeIdle_801FB2F8),    GUEST_CELL(Scene_GrantManorZenny),
    GUEST_CELL(Scene_RunGuardBribe),        GUEST_CELL(Scene_RunWalletEvent),
    GUEST_CELL(Scene_RunManorAlarm),        GUEST_CELL(Scene_RunManorRest)};
/* D_801FE304 */
SceneActorCell g_SceneManorActorHandlers[27] ALIGNED(4) = {
    GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FD0C4),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginManorShop),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginWoodsShop),
    GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FD15C),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginWallClimb),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginSideClimb),
    GUEST_CELL_AS(SceneActorCallback, Scene_FlagFirstSwitch),
    GUEST_CELL_AS(SceneActorCallback, Scene_FlagSecondSwitch),
    GUEST_CELL_AS(SceneActorCallback, Scene_MarkGuardSignal),
    GUEST_CELL_AS(SceneActorCallback, Scene_MarkManorHall),
    GUEST_CELL_AS(SceneActorCallback, Scene_MarkManorVault),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginGuardCapture),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginWoodsRest),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginWoodsSleep),
    GUEST_CELL_AS(SceneActorCallback, Scene_EnterCourtyardGate),
    GUEST_CELL_AS(SceneActorCallback, Scene_ManorCutsceneBegin),
    GUEST_CELL_AS(SceneActorCallback, Scene_OpenRoofHatch),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginFarmReturn),
    GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FD4E4),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginManorCamp),
    GUEST_CELL_AS(SceneActorCallback, Scene_OpenManorShop),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginManorZenny),
    GUEST_CELL_AS(SceneActorCallback, Scene_ReturnManorWallet),
    GUEST_CELL_AS(SceneActorCallback, Scene_TakeManorWallet),
    GUEST_CELL_AS(SceneActorCallback, Scene_MarkAlarmCleared),
    GUEST_CELL_AS(SceneActorCallback, Scene_DistractManorGuard),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginManorRest),
};

/* D_801FE370 */
GuestCallback g_Scenario02RunHandlers[1] = {
    GUEST_CELL(Party_JoinRei),
};

/* D_801FE374 */
GuestCallback g_Scenario02DispatchHandlers[2] = {
    GUEST_CELL(Scene_RemoveRei),
    GUEST_CELL(Scene_RemoveReiTeepo),
};
