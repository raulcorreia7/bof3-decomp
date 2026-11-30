/* area007: one source file; the bytes show no boundary inside this image. */
#include "area007_13.h"

/* Area_SelectionFromMessageChoice */
MATCH static s32 Area_StartScrollRoute0(void) {
    Area_ScrollStartRoute(0);
}

/* func_801F2C24 */
MATCH static void Area_StartScrollRoute1(void) {
    Area_ScrollStartRoute(1);
}

/* func_801F2C44 */
MATCH static void Area_StartScrollRoute2(void) {
    Area_ScrollStartRoute(2);
}

/* func_801F2C64 */
MATCH static s32 Area_StartScrollRoute3(void) {
    Area_ScrollStartRoute(3);
}

MATCH static void func_801F2C84(void) {
    Area_CellSetCode(18, 5, 0);
    Area_CellSetCode(18, 6, 0);
    Area_CellSetCode(18, 12, 0);
    Area_CellSetCode(18, 13, 0);
    Area_CellSetCode(14, 33, 0);
    Area_CellSetCode(14, 34, 0);
    Area_CellSetCode(27, 22, 0);
    Area_CellSetCode(28, 22, 0);
    Area_CellSetCode(32, 22, 0);
    Area_CellSetCode(33, 22, 0);
    Area_CellSetCode(32, 30, 0);
    Area_CellSetCode(32, 31, 0);
    Area_CellSetCode(17, 5, 80);
    Area_CellSetCode(17, 6, 80);
    Area_CellSetCode(17, 12, 80);
    Area_CellSetCode(17, 13, 80);
    Area_CellSetCode(13, 33, 80);
    Area_CellSetCode(13, 34, 80);
    Area_CellSetCode(27, 21, 80);
    Area_CellSetCode(28, 21, 80);
    Area_CellSetCode(32, 21, 80);
    Area_CellSetCode(33, 21, 80);
    Area_CellSetCode(31, 30, 80);
    Area_CellSetCode(31, 31, 80);
    Area_CellSetCode(1, 21, 0);
    Area_CellSetCode(1, 20, 0);
    Area_CellSetCode(1, 19, 0);
    Area_CellSetCode(2, 21, 0);
    Area_CellSetCode(2, 20, 0);
    Area_CellSetCode(2, 19, 0);
    Area_CellSetCode(21, 2, 0);
    Area_CellSetCode(22, 2, 0);
    Area_CellSetCode(21, 1, 0);
    Area_CellSetCode(22, 1, 0);
    Area_CellSetCode(38, 24, 0);
    Area_CellSetCode(38, 25, 0);
    Area_CellSetCode(39, 24, 0);
    Area_CellSetCode(39, 25, 0);
}

/* func_801F2EFC */
/* Stops the music sequence. */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}

#include "overlays/area/shared/Area_SubCameraOffsetY10.h"
#include "overlays/area/shared/Area_AddCameraOffsetY10.h"
#include "overlays/area/shared/Area_ResetCameraOffsetY.h"
