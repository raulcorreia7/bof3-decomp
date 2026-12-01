/* area019: one source file; the bytes show no boundary inside this image. */
#include "area019_13.h"

MATCH static s32 Area_PushCameraOut(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ += 0xA00;
}

MATCH static void func_801F2C2C(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ -= 0xA00;
}

MATCH static void Area_StartScrollRoute1(void) {
    Area_ScrollStartRoute(1);
}

MATCH static void Area_StartScrollRoute2(void) {
    Area_ScrollStartRoute(2);
}

MATCH static void Area_StartScrollRoute3(void) {
    Area_ScrollStartRoute(3);
}

MATCH static void Area_StartScrollRoute(void) {
    Area_ScrollStartRoute(4);
}

#include "overlays/area/shared/Area_ClearCellCodesColumns31And32.h"

/* Stops the music sequence. */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}
