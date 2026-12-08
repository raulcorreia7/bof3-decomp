#include "boss050_16.h"

OverlayHeader g_EmiOverlayHeader = {0x13C};
Callback      D_800C1804[3]      = {Boss_StartAttackEffect, Boss_StepAttackEffect, Effect_PlayOnce};
