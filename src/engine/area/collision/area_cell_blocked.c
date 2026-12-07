/* The blocked-cell test. */
#include "engine/game/00/game_00.h"

/* func_801A20F8 */
MATCH u8 Area_CellIsBlocked(u16 cell_x, u16 cell_y) {
    s32 code_type;

    code_type = Area_CellGetCode((s16)cell_x, (s16)cell_y) & 0xF0;
    switch (code_type) {
        case 0x10:
        case 0x20:
        case 0x30:
        case 0x40:
        case 0x50:
        case 0xA0:
        case 0xB0:
        case 0xF0:
            return 1;
        case 0x00:
        case 0x60:
        case 0xC0:
            return 0;
        case 0x70:
        case 0x80:
        default:
            return 0;
    }
}

/* func_801A21EC */
MATCH s32 Area_IsStepTooHighAt(s32 x, s32 y) {
    s32 step_height;

    step_height = Area_HeightGet(x, y, SELF(Actor)->direction & 0x7);
    if (g_ScratchPad.cells.bytes[0] != 0 && (step_height << 16) > 0x400000) {
        return 1;
    }
    return 0;
}

MATCH s32 func_801A223C(s32 x, s32 y) {
    return Area_IsStepTooHighAt(x, y) & BYTE_MASK;
}
