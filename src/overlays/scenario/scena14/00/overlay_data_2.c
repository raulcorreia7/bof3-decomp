#include "scena14_00.h"

/* D_801FC468 */
SceneActorCallback  g_SceneActorDispatch[22] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_TalkNinaCamp,
                                                           (SceneActorCallback)(void (*)(void))Scene_TalkReiCamp,
                                                           (SceneActorCallback)(void (*)(void))Scene_TalkGarrCamp,
                                                           (SceneActorCallback)(void (*)(void))Scene_TalkMomoCamp,
                                                           (SceneActorCallback)(void (*)(void))Scene_TalkPecoCamp,
                                                           (SceneActorCallback)(void (*)(void))Scene_BeginStationScroll,
                                                           (SceneActorCallback)(void (*)(void))Scene_BeginCardKeyB,
                                                           (SceneActorCallback)(void (*)(void))Scene_BeginCardKeyA,
                                                           (SceneActorCallback)(void (*)(void))Scene_JoinPartyRyuAdultReiNinaAdult,
                                                           (SceneActorCallback)(void (*)(void))Scene_SetPartyRyuAdultReiPeco,
                                                           (SceneActorCallback)(void (*)(void))Scene_SetPartyRyuAdultMomoPeco,
                                                           (SceneActorCallback)(void (*)(void))Party_SwapToWhelp,
                                                           (SceneActorCallback)(void (*)(void))Party_JoinRyuReiNinaAdult,
                                                           (SceneActorCallback)(void (*)(void))Party_JoinRyuNinaMomoYoung,
                                                           (SceneActorCallback)(void (*)(void))Scene_SetPartyRyuAdultGarrPeco,
                                                           (SceneActorCallback)(void (*)(void))Scene_SetPartyRyuAdultGarrNinaAdult,
                                                           (SceneActorCallback)(void (*)(void))Party_JoinRyuReiSaved,
                                                           (SceneActorCallback)(void (*)(void))Party_SwapToRyuNinaRei,
                                                           (SceneActorCallback)(void (*)(void))Party_LoadRyuGarrPecoAdult,
                                                           (SceneActorCallback)(void (*)(void))Scene_SetPartyRyuAdultNinaAdultRei,
                                                           (SceneActorCallback)(void (*)(void))Party_JoinRyuReiSavedCompanion,
                                                           (SceneActorCallback)(void (*)(void))Party_KeepOnlyRyuAdult};
/* D_801FC4C0 */
u8 g_SceneActorSlot ALIGNED(4)                          = 0x00;
