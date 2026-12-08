#include "scena10_00.h"

SceneActorCallback        g_SceneActorDispatch[10] ALIGNED(4) = {(SceneActorCallback)Scene_SetupDockParty,    (SceneActorCallback)Scene_SetupPartsParty, (SceneActorCallback)Scene_BeginDeisMeeting,
                                                                 (SceneActorCallback)Scene_BeginDockBriefing, (SceneActorCallback)Scene_UnlockPartsHunt, (SceneActorCallback)Scene_PickUpItem,
                                                                 (SceneActorCallback)Scene_BeginShipLaunch,   (SceneActorCallback)Scene_BeginShipReturn, (SceneActorCallback)Scene_AdvanceVoyageStep,
                                                                 (SceneActorCallback)Scene_MarkVoyageFlag};
u8                        D_801FE9A4[4] ALIGNED(4)            = {0x00, 0x00, 0x00, 0x00};
Callback                  D_801FE9A8[12] ALIGNED(4)           = {(Callback)Scene_BeginCaveTrigger,    (Callback)Scene_BeginGaistTalk,      (Callback)Scene_JoinPartyRyuAdultGarrNinaAdult,
                                                                 (Callback)Party_LoadRyuMomo,         (Callback)Party_JoinNinaAdult,       (Callback)Party_JoinMomo,
                                                                 (Callback)Party_RestoreSavedMembers, (Callback)Scene_RebuildRyuGarrParty, (Callback)Party_RemoveMomo,
                                                                 (Callback)Scene_RemoveMomo,          (Callback)Party_KeepOnlyRyuAdult,    (Callback)Scene_StashPartyExceptRyuAdult};
u8 g_SceneCameraActorSlot ALIGNED(4)                          = 0x00;
u8 g_SceneCameraShaking   ALIGNED(4)                          = 0x00;
