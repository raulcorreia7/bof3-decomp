/* area019: one source file; the bytes show no boundary inside this image. */
#include "area019_13.h"

/* func_801F2C04 */
MATCH s32 Area_PushCameraOut(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ += 0xA00;
}

MATCH void func_801F2C2C(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ -= 0xA00;
}

/* func_801F2C54 */
MATCH void Area_StartScrollRoute1(void) {
    Area_ScrollStartRoute(1);
}

/* func_801F2C74 */
MATCH void Area_StartScrollRoute2(void) {
    Area_ScrollStartRoute(2);
}

/* func_801F2C94 */
MATCH void Area_StartScrollRoute3(void) {
    Area_ScrollStartRoute(3);
}

/* func_801F2CB4 */
MATCH void Area_StartScrollRoute(void) {
    Area_ScrollStartRoute(4);
}

/* func_801F2CD4 */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(31, 76, 0);
    Area_CellSetCode(32, 76, 0);
    Area_CellSetCode(31, 77, 0);
    Area_CellSetCode(32, 77, 0);
    Area_CellSetCode(31, 3, 0);
    Area_CellSetCode(32, 3, 0);
    Area_CellSetCode(31, 2, 0);
    Area_CellSetCode(32, 2, 0);
}

/* func_801F2D6C */
/* Stops the music sequence. */
MATCH void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}
