#include "area008_13.h"

Callback g_AreaModeRoutines[10] = {
    func_801F2C5C, func_801F2C88, func_801F2D24, func_801F2E1C, Area_DrawSelectMode, func_801F2F78, func_801F3010, func_801F30B8, Area_DrawSelectMode_801F317C, func_801F31D0,
};
Callback D_801F46B0[15] = {
    func_801F3288, func_801F32AC,           func_801F3344, func_801F33F0, func_801F34FC, func_801F357C,           Area_DoNothing, func_801F365C,
    func_801F36DC, Area_DoNothing_801F37B4, func_801F37BC, func_801F385C, func_801F38DC, Area_DoNothing_801F39B4, func_801F39BC,
};
Callback g_AreaMode2Routines[3] = {
    func_801F3AA8,
    func_801F3AE8,
    func_801F3BB4,
};
