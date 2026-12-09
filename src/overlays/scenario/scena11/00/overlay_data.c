#include "scena11_00.h"

/* D_801FAF24 */
SceneActorCell g_SceneActorDispatch[15] ALIGNED(4) = {
    GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FA5F8),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginBoatArrival),
    GUEST_CELL_AS(SceneActorCallback, Scene_ShisuIngredientsBegin),
    GUEST_CELL_AS(SceneActorCallback, Scene_CafeBegin),
    GUEST_CELL_AS(SceneActorCallback, Scene_CheckShisuItems),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginParchShisu),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginIdleWait),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginVoyageTalk),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginVoyageEnd),
    GUEST_CELL_AS(SceneActorCallback, Scene_StartHarborEvent),
    GUEST_CELL_AS(SceneActorCallback, Scene_StartDeckEvent),
    GUEST_CELL_AS(SceneActorCallback, Scene_ResetDeckEvent),
    GUEST_CELL_AS(SceneActorCallback, Scene_StartSeaEvent),
    GUEST_CELL_AS(SceneActorCallback, Scene_ResumeSeaEvent),
    GUEST_CELL_AS(SceneActorCallback, Scene_RetryCafeGame),
};

/* D_801FAF60 */
GuestCallback g_Scenario11RunHandlers[9] = {
    GUEST_CELL(Scene_JoinAdultNinaMomo), GUEST_CELL(Scene_JoinAdultNina),
    GUEST_CELL(Scene_JoinMomo),          GUEST_CELL(Scene_JoinAdultNinaMomo_801FAC48),
    GUEST_CELL(Scene_JoinMomoWithGarr),  GUEST_CELL(Scene_JoinMomo_801FACD8),
    GUEST_CELL(Scene_JoinMomoPeco),      GUEST_CELL(Scene_JoinPeco),
    GUEST_CELL(Scene_JoinReiGarr),
};

/* D_801FAF84 */
GuestCallback g_Scenario11DispatchHandlers[5] = {
    GUEST_CELL(Scene_RemoveRei),  GUEST_CELL(Scene_RemoveGarr),      GUEST_CELL(Scene_RemovePeco),
    GUEST_CELL(Scene_RemoveMomo), GUEST_CELL(Scene_RemoveAdultNina),
};
