#include "area197_13.h"

/* func_801F2DA4 */
MATCH void Area_ChimeraShardsFall(void) {
    MATRIX matrix;
    u8     first;
    u8     second;

    if (SELF(Actor)->header.step == 0) {
        g_AreaSceneMode = 1;
        Area_CellSetPalette(2, 119);
        SELF(Actor)->header.step++;
    }
    Camera_SetMatrix(&matrix);
    first  = Area_ChimeraMoveChips();
    second = Area_ChimeraMoveDots();
    if (first != 0 || second != 0) {
        return;
    }
    SELF(Actor)->header.mode++;
}
