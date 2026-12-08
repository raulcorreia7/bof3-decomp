#include "scena13_00.h"

/* D_801FBFB8 */
SceneActorCallback g_SceneActorDispatch[13] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_AdvanceActor,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginColonyTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDragnierReunion,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginElderEvent,
                                                          (SceneActorCallback)(void (*)(void))Scene_JoinPartyRyuAdultPecoMomo,
                                                          (SceneActorCallback)(void (*)(void))Party_SwapToRyuReiNina,
                                                          (SceneActorCallback)(void (*)(void))Scene_LoadPartyRyuAdult,
                                                          (SceneActorCallback)(void (*)(void))Party_RestoreSavedParty,
                                                          (SceneActorCallback)(void (*)(void))Scene_SetPartyRyuAdultMomoNinaAdult,
                                                          (SceneActorCallback)(void (*)(void))Party_ReplaceWithRyuReiGarr,
                                                          (SceneActorCallback)(void (*)(void))Scene_JoinRei,
                                                          (SceneActorCallback)(void (*)(void))Scene_JoinGarr,
                                                          (SceneActorCallback)(void (*)(void))Scene_ModeIdle_801FBEE8};
