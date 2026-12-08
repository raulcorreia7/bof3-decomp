#include "boss036_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader = {0x136};
Callback      D_800C1804[3]      = {Boss_InitCastOverlay, Boss_StepCastOverlay, Boss_ResetEffect};
