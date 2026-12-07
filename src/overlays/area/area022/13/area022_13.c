/* area022: one source file; the bytes show no boundary inside this image. */
#include "area022_13.h"

/* func_801F2C04 */
MATCH static s32 Area_AnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 30, 50);
}

/* func_801F2C44 */
MATCH static void Area_AnswerSelectValue_801F2C44(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 60, 70);
}

/* func_801F2C84 */
MATCH static void Area_AnswerSelectValue_801F2C84(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 11, 20);
}

/* func_801F2CC4 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(3, 7, 0);
    Area_CellSetCode(3, 8, 0);
    Area_CellSetCode(4, 7, 0);
    Area_CellSetCode(4, 8, 0);
}
