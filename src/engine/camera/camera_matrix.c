/* The camera matrix and the point projection. */
#include "engine/game/00/game_00.h"

/* func_801AFE18 */
MATCH void* Camera_SetMatrix(void* out_matrix) {
    SVECTOR scale;
    VECTOR  projected;
    MATRIX  matrix;

    RotMatrix(&g_AreaCamera.angle, &matrix);
    scale.vx = ((u32)g_AreaCamera.x >> 1);
    scale.vy = (g_AreaCamera.y >> 1);
    /* FAKE: retail reads the camera height as u32. */
    scale.vz = ((LOWU(g_AreaCamera.height)) >> 1);
    ApplyMatrix(&matrix, &scale, &projected);
    matrix.t[0] = projected.vx + g_AreaCameraOffsetX;
    matrix.t[1] = projected.vy + g_AreaCameraOffsetY;
    matrix.t[2] = projected.vz + g_AreaCameraOffsetZ + 0x1194;
    RotMatrix(&g_AreaCamera.angle, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    return out_matrix;
}

/* func_801AFF04 */
MATCH void Camera_ProjectPoint(s32* pos, DVECTOR* screen_xy) {
    SVECTOR vec;
    long    p;
    long    flag;

    setVector(&vec, (pos[0] >> 9) - AREA_CELL_ORIGIN, (pos[1] >> 9) - AREA_CELL_ORIGIN,
              (-(s16)(u16)COORD_INT(((WorldPos*)pos)->z) / 2));
    RotTransPers(&vec, (long*)screen_xy, &p, &flag);
}
