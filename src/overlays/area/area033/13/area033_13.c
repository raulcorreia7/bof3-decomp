/* area033: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area033_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.h"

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

MATCH void func_801F2E20(void) {
    s32 x;
    s32 y;
    s32 scaled;
    u8* scratch;

    scaled = g_Game.members[0].work[0] * g_Game.members[0].arg.count;
    x      = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);
    y      = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].work[1] * g_Game.members[0].arg.count);

    scratch                 = SELF(u8);
    *(s32*)(scratch + 0x0C) = x;
    *(s32*)(scratch + 0x10) = y;

    /* The step stores re-read the work cell: the compiler must assume a call
     * may have changed it. */
    if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {
        SELF(Actor)->param.value = 1;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {
        SELF(Actor)->param.value = 2;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {
        SELF(Actor)->param.value = 3;
    } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        SELF(Actor)->param.value = 4;
    } else {
        SELF(Actor)->param.value = 0;
    }

    D_801F4F64[SELF(Actor)->header.mode]();
}

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(33);
