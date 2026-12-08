#include "scena11_00.h"

/* D_801FAF24 */
SceneActorCallback g_SceneActorDispatch[15] ALIGNED(4) = {
    (SceneActorCallback)Scene_ModeIdle_801FA5F8,     (SceneActorCallback)Scene_BeginBoatArrival,
    (SceneActorCallback)Scene_ShisuIngredientsBegin, (SceneActorCallback)Scene_CafeBegin,
    (SceneActorCallback)Scene_CheckShisuItems,       (SceneActorCallback)Scene_BeginParchShisu,
    (SceneActorCallback)Scene_BeginIdleWait,         (SceneActorCallback)Scene_BeginVoyageTalk,
    (SceneActorCallback)Scene_BeginVoyageEnd,        (SceneActorCallback)Scene_StartHarborEvent,
    (SceneActorCallback)Scene_StartDeckEvent,        (SceneActorCallback)Scene_ResetDeckEvent,
    (SceneActorCallback)Scene_StartSeaEvent,         (SceneActorCallback)Scene_ResumeSeaEvent,
    (SceneActorCallback)Scene_RetryCafeGame,
};

/* D_801FAF60 */
Callback g_Scenario11RunHandlers[9] = {
    Scene_JoinAdultNinaMomo, Scene_JoinAdultNina,     Scene_JoinMomo,     Scene_JoinAdultNinaMomo_801FAC48,
    Scene_JoinMomoWithGarr,  Scene_JoinMomo_801FACD8, Scene_JoinMomoPeco, Scene_JoinPeco,
    Scene_JoinReiGarr,
};

/* D_801FAF84 */
Callback g_Scenario11DispatchHandlers[5] = {
    Scene_RemoveRei, Scene_RemoveGarr, Scene_RemovePeco, Scene_RemoveMomo, Scene_RemoveAdultNina,
};
