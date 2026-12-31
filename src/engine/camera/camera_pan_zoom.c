/* The camera pan and zoom: run, start, step and end. */
#include "engine/game/00/game_00.h"
#include "platform/port.h"

/* func_8019AC34 */
/* Runs the pan mode of the current type 0x31 actor, then asks for two camera refreshes. */
/* func_8019AC34 */
MATCH void Camera_PanZoomUpdate(void) {
    SYS_DISPATCH_BYTE(g_CameraZoomPanModeHandlers, SELF(Actor)->header.mode);
    g_AreaCameraRefreshCount = 2;
}

/* func_8019AC84 */
/* Starts the angle pan and sets the per-frame step of the camera z offset toward the actor's target. */
/* func_8019AC84 */
MATCH void Camera_PanZoomStart(void) {
    Actor* work;

    Camera_PanAngleStart();
    work        = SELF(Actor);
    work->vel.y = DivSafe(Shl32(work->vel.x - g_AreaCameraOffsetZ, 0x10), work->timer);
}

/* func_8019ACF4 */
/* Steps the angle pan and moves the camera z offset toward the target, stopping at it. */
/* func_8019ACF4 */
MATCH void Camera_PanZoomStep(void) {
    Actor* work;
    s32    pos;
    s32    step;

    Camera_PanAngleStep();
    work                = SELF(Actor);
    pos                 = TO_COORD(g_AreaCameraOffsetZ) + work->vel.y;
    /* FAKE: volatile re-read keeps the direction load before the store. */
    step                = FAKE_VOLATILE(s32, work->vel.y);
    g_AreaCameraOffsetZ = FIX_INT(pos);
    if (step < 0) {
        CLAMP_MIN(g_AreaCameraOffsetZ, work->vel.x);
    } else {
        if (g_AreaCameraOffsetZ > work->vel.x) {
            g_AreaCameraOffsetZ = work->vel.x;
        }
    }
}

/* func_8019AD70 */
/* Sets the camera z offset to the target and ends the angle pan. */
/* func_8019AD70 */
MATCH void Camera_PanZoomEnd(void) {
    Actor* work;

    work                = SELF(Actor);
    g_AreaCameraOffsetZ = work->vel.x;
    Camera_PanAngleEnd();
}
