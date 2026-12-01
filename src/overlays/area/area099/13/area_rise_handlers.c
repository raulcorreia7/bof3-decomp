#include "area099_13.h"

Callback g_AreaRiseHandlers[2] = {Area_RiseStart, Area_RiseStep};

s8 D_801F4990[16] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};

Callback g_AreaHopHandlers[2] = {Area_HopStart, Area_HopStep};
