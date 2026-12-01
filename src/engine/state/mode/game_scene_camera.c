/* The scene camera: update, run, orbit and end. */
#include "engine/game/00/game_00.h"

MATCH void Game_SceneCameraUpdate(void) {
    Callback* entry;
    Callback  handler;

    entry   = &g_GameSceneCameraStepHandlers[g_GameEntrySubstate];
    handler = *entry;
    handler();
}

MATCH void Game_RunScene(void) {
    Area_SceneDispatch();
    Game_RunSceneFrame();
    if (g_GameStateIndex == GAME_REQUEST_IDLE) {
        g_GameEntryState = GAME_MODE_FIELD;
    }
}

MATCH void Game_SceneCameraOrbit(void) {
    Game_CameraOrbitByPad();
    Game_RunSceneFrame();
}

MATCH void Game_SceneCameraEnd(void) {
    Game_EaseCameraToRest();
    Game_RunSceneFrame();
    if ((g_AreaCameraAngle.vx == -0x2AA) && (g_AreaCameraAngle.vz == 512)) {
        g_GameEntrySubstate = 0;
    }
}
