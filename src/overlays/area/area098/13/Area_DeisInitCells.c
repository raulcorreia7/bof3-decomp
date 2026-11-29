#include "area098_13.h"

/* func_801F5DD0 */
MATCH void Area_DeisInitCells(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        Area_CellSetCode(i + 4, 5, 0x50);
    }
}
