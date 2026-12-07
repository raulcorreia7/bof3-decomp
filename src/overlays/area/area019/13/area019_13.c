/* area019: one source file; the bytes show no boundary inside this image. */
#include "area019_13.h"

/* func_801F2C04 */
MATCH static s32 Area_PushCameraOut(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ += 0xA00;
}

MATCH static void func_801F2C2C(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ -= 0xA00;
}

/* func_801F2C54 */
MATCH static void Area_StartScrollRoute1(void) {
    Area_ScrollStartRoute(1);
}

/* func_801F2C74 */
MATCH static void Area_StartScrollRoute2(void) {
    Area_ScrollStartRoute(2);
}

/* func_801F2C94 */
MATCH static void Area_StartScrollRoute3(void) {
    Area_ScrollStartRoute(3);
}

/* func_801F2CB4 */
MATCH static void Area_StartScrollRoute(void) {
    Area_ScrollStartRoute(4);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ClearCellCodesColumns31And32.inc.c"

/* func_801F2D6C */
/* Stops the music sequence. */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}
