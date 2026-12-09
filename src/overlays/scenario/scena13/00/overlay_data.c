#include "scena13_00.h"

/* D_801FBFB8 */
SceneActorCell g_SceneActorDispatch[4] ALIGNED(4) = {
    GUEST_CELL_AS(SceneActorCallback, Scene_AdvanceActor),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginColonyTalk),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginDragnierReunion),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginElderEvent),
};

/* D_801FBFC8 */
GuestCallback g_Scenario13RunHandlers[8] = {
    GUEST_CELL(Scene_JoinPartyRyuAdultPecoMomo),
    GUEST_CELL(Party_SwapToRyuReiNina),
    GUEST_CELL(Scene_LoadPartyRyuAdult),
    GUEST_CELL(Party_RestoreSavedParty),
    GUEST_CELL(Scene_SetPartyRyuAdultMomoNinaAdult),
    GUEST_CELL(Party_ReplaceWithRyuReiGarr),
    GUEST_CELL(Scene_JoinRei),
    GUEST_CELL(Scene_JoinGarr),
};

/* D_801FBFE8 */
GuestCallback g_Scenario13DispatchHandlers[1] = {
    GUEST_CELL(Scene_ModeIdle_801FBEE8),
};
