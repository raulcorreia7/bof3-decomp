#include "magic101_03.h"

Callback g_BMagicEffectModeHandlers[1] = {BMagic_TyphoonSpiralRun};

u16 D_801EFCC0[16] = {0x0002, 0x0006, 0x000D, 0x000B, 0x0000, 0x0008, 0x0004, 0x000C, 0x0001, 0x0007, 0x0003, 0x0005, 0x000E, 0x000A, 0x0009, 0x000F};

u16 D_801EFCE0[4] = {0x000F, 0x0000, 0x001F, 0x002F};

Callback D_801EFCE8[5] = {BMagic_TyphoonSpiralStart, BMagic_TyphoonSpiralGrow, BMagic_TyphoonSpiralHold, func_801EF690, func_801EF700};
