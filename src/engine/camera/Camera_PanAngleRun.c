#include "engine/game/00/game_00.h"

/* func_8019A8B4 */
MATCH void Camera_PanAngleRun(void) {
    g_CameraAnglePanModeRoutines[SELF(Actor)->header.mode]();
    g_AreaCameraRefreshCount = 2;
}
