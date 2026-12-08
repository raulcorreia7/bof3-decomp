#include "scena05_00.h"

/* D_801FD644 */
SceneActorCallback g_SceneActorDispatch[9] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_ModeIdle_801FCA98, (SceneActorCallback)(void (*)(void))Scene_BeginArenaPan,    (SceneActorCallback)(void (*)(void))Scene_BeginPlantRest,
    (SceneActorCallback)(void (*)(void))Scene_BeginContestWait,  (SceneActorCallback)(void (*)(void))Scene_BeginPartnerSwap, (SceneActorCallback)(void (*)(void))Scene_ContestFirstFightBegin,
    (SceneActorCallback)(void (*)(void))Scene_EmitaiFightBegin,  (SceneActorCallback)(void (*)(void))Scene_BeginGarrMatch,   (SceneActorCallback)(void (*)(void))Scene_PromptPartnerSwap};
/* D_801FD668 */
u8 g_SceneDumpCellTriggers[12] ALIGNED(4) = {0x34, 0x84, 0x10, 0x07, 0x02, 0x34, 0x84, 0x13, 0x07, 0x02, 0x00, 0x00};
s8 (*g_SceneDumpCellHandlers[18])(void)
    ALIGNED(4)               = {(s8 (*)(void))(void (*)(void))Scene_PullDumpLever,     (s8 (*)(void))(void (*)(void))Scene_OpenDumpGate,   (s8 (*)(void))(void (*)(void))Scene_JoinMomoNinaPeco,
                                (s8 (*)(void))(void (*)(void))Party_JoinNinaYoung,     (s8 (*)(void))(void (*)(void))Party_JoinMomo,       (s8 (*)(void))(void (*)(void))Party_JoinPeco,
                                (s8 (*)(void))(void (*)(void))Party_JoinRyuYoung,      (s8 (*)(void))(void (*)(void))Party_LoadMomo,       (s8 (*)(void))(void (*)(void))Scene_JoinNinaYoung,
                                (s8 (*)(void))(void (*)(void))Party_LoadPeco,          (s8 (*)(void))(void (*)(void))Party_JoinGarr,       (s8 (*)(void))(void (*)(void))Scene_JoinNina,
                                (s8 (*)(void))(void (*)(void))Scene_JoinNina_801FD49C, (s8 (*)(void))(void (*)(void))Scene_RemoveMomoNina, (s8 (*)(void))(void (*)(void))Scene_RemoveNina,
                                (s8 (*)(void))(void (*)(void))Scene_RemoveMomo,        (s8 (*)(void))(void (*)(void))Scene_RemovePeco,     (s8 (*)(void))(void (*)(void))Scene_RemoveRyuYoung};
u8 D_801FD6BC[72] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
