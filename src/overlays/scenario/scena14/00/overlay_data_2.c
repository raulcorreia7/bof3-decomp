#include "scena14_00.h"

/* D_801FC468 */
SceneActorCell g_SceneActorDispatch[8] ALIGNED(4) = {
    GUEST_CELL_AS(SceneActorCallback, Scene_TalkNinaCamp),  GUEST_CELL_AS(SceneActorCallback, Scene_TalkReiCamp),
    GUEST_CELL_AS(SceneActorCallback, Scene_TalkGarrCamp),  GUEST_CELL_AS(SceneActorCallback, Scene_TalkMomoCamp),
    GUEST_CELL_AS(SceneActorCallback, Scene_TalkPecoCamp),  GUEST_CELL_AS(SceneActorCallback, Scene_BeginStationScroll),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginCardKeyB), GUEST_CELL_AS(SceneActorCallback, Scene_BeginCardKeyA),
};

/* D_801FC488 */
GuestCallback g_Scenario14RunHandlers[13] = {
    GUEST_CELL(Scene_JoinPartyRyuAdultReiNinaAdult),
    GUEST_CELL(Scene_SetPartyRyuAdultReiPeco),
    GUEST_CELL(Scene_SetPartyRyuAdultMomoPeco),
    GUEST_CELL(Party_SwapToWhelp),
    GUEST_CELL(Party_JoinRyuReiNinaAdult),
    GUEST_CELL(Party_JoinRyuNinaMomoYoung),
    GUEST_CELL(Scene_SetPartyRyuAdultGarrPeco),
    GUEST_CELL(Scene_SetPartyRyuAdultGarrNinaAdult),
    GUEST_CELL(Party_JoinRyuReiSaved),
    GUEST_CELL(Party_SwapToRyuNinaRei),
    GUEST_CELL(Party_LoadRyuGarrPecoAdult),
    GUEST_CELL(Scene_SetPartyRyuAdultNinaAdultRei),
    GUEST_CELL(Party_JoinRyuReiSavedCompanion),
};

/* D_801FC4BC */
GuestCallback g_Scenario14DispatchHandlers[1] = {
    GUEST_CELL(Party_KeepOnlyRyuAdult),
};
/* D_801FC4C0 */
u8 g_SceneActorSlot ALIGNED(4) = 0x00;
