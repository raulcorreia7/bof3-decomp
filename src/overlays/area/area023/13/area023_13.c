/* area023: one source file; the bytes show no boundary inside this image. */
#include "area023_13.h"

#include "overlays/area/shared/UI_MessageClear.inc.c"

#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F2C88 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(72, 11, 0);
    Area_CellSetCode(73, 11, 0);
    Area_CellSetCode(72, 12, 0);
    Area_CellSetCode(73, 12, 0);
}

/* func_801F2CE0 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(72, 11, 0xC0);
    Area_CellSetCode(73, 11, 0xC0);
    Area_CellSetCode(72, 12, 0xA1);
    Area_CellSetCode(73, 12, 0xA1);
}

MATCH static void func_801F2D38(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0x12;
}

MATCH static void func_801F2D60(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + 0x12;
}

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"
