#include "scena05_00.h"

/* D_801FD644 */
SceneActorCell g_SceneActorDispatch[9] ALIGNED(4) = {GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FCA98),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_BeginArenaPan),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_BeginPlantRest),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_BeginContestWait),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_BeginPartnerSwap),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_ContestFirstFightBegin),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_EmitaiFightBegin),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_BeginGarrMatch),
                                                     GUEST_CELL_AS(SceneActorCallback, Scene_PromptPartnerSwap)};
/* D_801FD668 */
u8 g_SceneDumpCellTriggers[12] ALIGNED(4) = {0x34, 0x84, 0x10, 0x07, 0x02, 0x34, 0x84, 0x13, 0x07, 0x02, 0x00, 0x00};
/* D_801FD674 */
SceneTriggerCell g_SceneDumpCellHandlers[2] ALIGNED(4) = {
    GUEST_CELL_AS(SceneTriggerCallback, Scene_PullDumpLever),
    GUEST_CELL_AS(SceneTriggerCallback, Scene_OpenDumpGate),
};

/* D_801FD67C */
GuestCallback g_Scenario05RunHandlers[11] = {
    GUEST_CELL(Scene_JoinMomoNinaPeco), GUEST_CELL(Party_JoinNinaYoung),     GUEST_CELL(Party_JoinMomo),
    GUEST_CELL(Party_JoinPeco),         GUEST_CELL(Party_JoinRyuYoung),      GUEST_CELL(Party_LoadMomo),
    GUEST_CELL(Scene_JoinNinaYoung),    GUEST_CELL(Party_LoadPeco),          GUEST_CELL(Party_JoinGarr),
    GUEST_CELL(Scene_JoinNina),         GUEST_CELL(Scene_JoinNina_801FD49C),
};

/* D_801FD6A8 */
GuestCallback g_Scenario05DispatchHandlers[5] = {
    GUEST_CELL(Scene_RemoveMomoNina), GUEST_CELL(Scene_RemoveNina),     GUEST_CELL(Scene_RemoveMomo),
    GUEST_CELL(Scene_RemovePeco),     GUEST_CELL(Scene_RemoveRyuYoung),
};
u8 D_801FD6BC[72] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
