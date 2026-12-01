#include "magic043_03.h"

Callback g_BMagicEffectModeHandlers[1] = {BMagic_WardOfLightMoteRun};

Callback D_801EFC8C[4] = {BMagic_WardOfLightMoteLaunch, BMagic_WardOfLightMoteGrow, BMagic_WardOfLightMoteFly, func_801EF64C};

u16 D_801EFC9C[4] = {0x0400, 0x0800, 0x0C00, 0x0000};
