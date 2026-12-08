/* area033: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area033_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

MATCH static void func_801F2C38(void) {
    Area_CellSetCode(58, 28, 0);
    Area_CellSetCode(59, 28, 0);
    Area_CellSetCode(58, 29, 0);
    Area_CellSetCode(59, 29, 0);
    Area_CellSetCode(58, 31, 0);
    Area_CellSetCode(59, 31, 0);
    Area_CellSetCode(58, 32, 0);
    Area_CellSetCode(59, 32, 0);
}

/* func_801F2CD0 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(17, 21, 0);
    Area_CellSetCode(17, 22, 0);
    Area_CellSetCode(18, 22, 0);
}

MATCH void func_801F2D18(void){WORLD_MAP_SHOW_MESSAGE(D_801F4EA4, WORLD_MAP_MESSAGE_ROWS)}

#define AREA_STEP_WORLDMAP_CELL_FUNC     func_801F2E20
#define AREA_STEP_WORLDMAP_CELL_HANDLERS D_801F4F64
#include "overlays/area/shared/Area_StepWorldMapCell.inc.c"
