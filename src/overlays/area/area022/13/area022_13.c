/* area022: one source file; the bytes show no boundary inside this image. */
#include "area022_13.h"

MATCH s32 func_801F2C04(void) {
    WorldMap_SelectAnswerValue(0xFFFFu, 30, 50);
}

MATCH void func_801F2C44(void) {
    WorldMap_SelectAnswerValue(0xFFFFu, 60, 70);
}

MATCH void func_801F2C84(void) {
    WorldMap_SelectAnswerValue(0xFFFFu, 11, 20);
}

MATCH void func_801F2CC4(void) {
    Area_CellSetCode(3, 7, 0);
    Area_CellSetCode(3, 8, 0);
    Area_CellSetCode(4, 7, 0);
    Area_CellSetCode(4, 8, 0);
}
