#include "boss052_16.h"

OverlayHeader g_EmiOverlayHeader = {0x13E};
Callback      D_800C1804[3]      = {Boss_InitCastOverlay, Boss_StepCastOverlay, Boss_ResetEffect};
