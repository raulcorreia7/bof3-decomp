#include "engine/game/00/game_00.h"

/* func_8019AD70 */
/* Sets the camera z offset to the target and ends the angle pan. */
MATCH void Camera_PanZoomEnd(void) {
    Actor* work;

    work                = SELF(Actor);
    g_AreaCameraOffsetZ = work->vel.x;
    Camera_PanAngleEnd();
}
