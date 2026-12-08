#include "scena10_00.h"

/* D_801FE97C */
SceneActorCallback g_SceneActorDispatch[10] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_SetupDockParty,
                                                          (SceneActorCallback)(void (*)(void))Scene_SetupPartsParty,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDeisMeeting,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockBriefing,
                                                          (SceneActorCallback)(void (*)(void))Scene_UnlockPartsHunt,
                                                          (SceneActorCallback)(void (*)(void))Scene_PickUpItem,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipLaunch,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipReturn,
                                                          (SceneActorCallback)(void (*)(void))Scene_AdvanceVoyageStep,
                                                          (SceneActorCallback)(void (*)(void))Scene_MarkVoyageFlag};
u8                 D_801FE9A4[4] ALIGNED(4)            = {0x00, 0x00, 0x00, 0x00};
Callback           D_801FE9A8[12] ALIGNED(4)           = {(Callback)Scene_BeginCaveTrigger,
                                                          (Callback)Scene_BeginGaistTalk,
                                                          (Callback)Scene_JoinPartyRyuAdultGarrNinaAdult,
                                                          (Callback)Party_LoadRyuMomo,
                                                          (Callback)Party_JoinNinaAdult,
                                                          (Callback)Party_JoinMomo,
                                                          (Callback)Party_RestoreSavedMembers,
                                                          (Callback)Scene_RebuildRyuGarrParty,
                                                          (Callback)Party_RemoveMomo,
                                                          (Callback)Scene_RemoveMomo,
                                                          (Callback)Party_KeepOnlyRyuAdult,
                                                          (Callback)Scene_StashPartyExceptRyuAdult};
/* D_801FE9D8 */
u8 g_SceneCameraActorSlot ALIGNED(4)                   = 0x00;
/* D_801FE9DC */
u8 g_SceneCameraShaking   ALIGNED(4)                   = 0x00;
