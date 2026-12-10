#include "scena09_00.h"

/* D_801FE3EC */
GuestCallback g_SceneStateHandlers[17] ALIGNED(4) = {
    GUEST_CELL(Scene_ModeIdle),           GUEST_CELL(Scene_RunEygnockRoad),    GUEST_CELL(Scene_RunPlantArrival),
    GUEST_CELL(Scene_RunYggdrasilMeet),   GUEST_CELL(Scene_RunPlantSwitches),  GUEST_CELL(Scene_RunPlantTalk),
    GUEST_CELL(Scene_RunFactoryConsoles), GUEST_CELL(Scene_RunFactoryRooms),   GUEST_CELL(Scene_RunFactorySlug),
    GUEST_CELL(Scene_RunFactoryBoss),     GUEST_CELL(Scene_RunCastleTalk),     GUEST_CELL(Scene_RunAngelTower),
    GUEST_CELL(Scene_ModeIdle_801FC588),  GUEST_CELL(Scene_ModeIdle_801FC5DC), GUEST_CELL(Scene_RunPlantCamp),
    GUEST_CELL(Scene_RunWyndiaEscape),    GUEST_CELL(Scene_RunRhapalaGate)};
/* D_801FE430 */
u8             g_SceneShakeOffsets[4] ALIGNED(4)   = {0x00, 0x01, 0x00, 0xFF};
/* D_801FE434 */
SceneActorCell g_SceneActorDispatch[16] ALIGNED(4) = {GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC624),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginPlantTalk),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginPlantPrompt),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginPlantSwitch),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginCastleTalk),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_SkipCastleTalk),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_ClearTriggerActor),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_UnlockSecondConsole),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginFactoryRest),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_UnlockThirdConsole),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_MarkFactoryEvent),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_UnlockFourthConsole),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC870),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginWyndiaIntro),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginCastleArrival),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginCastleMeeting)};
/* D_801FE474 */
u8             g_SceneTriggerCells[72] ALIGNED(4)  = {
    0x75, 0x55, 0x2E, 0x07, 0x01, 0x75, 0x55, 0x2B, 0x07, 0x01, 0x75, 0x52, 0x30, 0x07, 0x01, 0x75, 0x52, 0x29,
    0x07, 0x01, 0x76, 0x41, 0x12, 0x07, 0x01, 0x76, 0x3C, 0x0D, 0x07, 0x01, 0x77, 0x4F, 0x43, 0x07, 0x01, 0x77,
    0x4F, 0x3F, 0x07, 0x01, 0x77, 0x4F, 0x3B, 0x07, 0x01, 0x77, 0x3C, 0x46, 0x07, 0x01, 0x77, 0x3C, 0x44, 0x07,
    0x01, 0x77, 0x48, 0x4C, 0x07, 0x01, 0x77, 0x0D, 0x0C, 0x05, 0x01, 0x27, 0x58, 0x0D, 0x01, 0x02, 0x00, 0x00};
/* D_801FE4BC */
SceneTriggerCell g_SceneTriggerHandlers[14] ALIGNED(4) = {
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckFirstConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckSecondConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckThirdConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckFourthConsole),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckUpperDoor),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckLowerDoor),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ReadFirstTerminal),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ReadSecondTerminal),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ReadThirdTerminal),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ReadFourthTerminal),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_ReadFifthTerminal),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_TogglePowerSwitch),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckFactoryExit),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_CheckReiLock),
};

/* D_801FE4F4 */
GuestCallback g_Scenario09RunHandlers[14] = {
    GUEST_CELL(Scene_JoinAdultNinaWithGarr), GUEST_CELL(Scene_JoinGarrWithAdultNina),
    GUEST_CELL(Scene_JoinAdultNinaMomo),     GUEST_CELL(Scene_JoinMomo),
    GUEST_CELL(Scene_JoinAdultNina),         GUEST_CELL(Party_JoinPeco),
    GUEST_CELL(Scene_JoinMomoPeco),          GUEST_CELL(Scene_JoinPeco),
    GUEST_CELL(Scene_JoinMomoWithPeco),      GUEST_CELL(Scene_RebuildRyuGarrParty),
    GUEST_CELL(Scene_JoinAdultNinaWithRei),  GUEST_CELL(Scene_JoinReiAdultNina),
    GUEST_CELL(Scene_JoinReiWithAdultNina),  GUEST_CELL(Scene_JoinRyuAdult),
};

/* D_801FE52C */
GuestCallback g_Scenario09DispatchHandlers[10] = {
    GUEST_CELL(Scene_RemoveRei),
    GUEST_CELL(Scene_RemoveReiGarr),
    GUEST_CELL(Scene_RemoveGarr),
    GUEST_CELL(Scene_RemoveGarrAdultNina),
    GUEST_CELL(Scene_RemoveReiAdultNina),
    GUEST_CELL(Scene_RemoveAdultNina),
    GUEST_CELL(Scene_StashPartyExceptRyuAdult),
    GUEST_CELL(Scene_RemoveMomo),
    GUEST_CELL(Scene_RemovePeco),
    GUEST_CELL(Scene_RemoveRyuAdult),
};
/* D_801FE554 */
u8 g_SceneCameraActorSlot ALIGNED(4) = 0x00;
