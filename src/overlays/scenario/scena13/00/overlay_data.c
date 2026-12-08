#include "scena13_00.h"

SceneActorCallback g_SceneActorDispatch[13] ALIGNED(4) = {(SceneActorCallback)Scene_AdvanceActor,
                                                          (SceneActorCallback)Scene_BeginColonyTalk,
                                                          (SceneActorCallback)Scene_BeginDragnierReunion,
                                                          (SceneActorCallback)Scene_BeginElderEvent,
                                                          (SceneActorCallback)Scene_JoinPartyRyuAdultPecoMomo,
                                                          (SceneActorCallback)Party_SwapToRyuReiNina,
                                                          (SceneActorCallback)Scene_LoadPartyRyuAdult,
                                                          (SceneActorCallback)Party_RestoreSavedParty,
                                                          (SceneActorCallback)Scene_SetPartyRyuAdultMomoNinaAdult,
                                                          (SceneActorCallback)Party_ReplaceWithRyuReiGarr,
                                                          (SceneActorCallback)Scene_JoinRei,
                                                          (SceneActorCallback)Scene_JoinGarr,
                                                          (SceneActorCallback)Scene_ModeIdle_801FBEE8};
