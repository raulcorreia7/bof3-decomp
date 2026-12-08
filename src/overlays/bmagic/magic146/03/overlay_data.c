#include "magic146_03.h"

Callback     g_BMagicEffectModeHandlers[1] ALIGNED(4)       = {(Callback)BMagic_NotingTargetUpdate};
Callback     g_BMagicNotingTargetStepHandlers[2] ALIGNED(4) = {(Callback)BMagic_NotingTargetStart, (Callback)Effect_EndOnZeroTick};
Callback     g_BMagicNotingQuadModeHandlers[1] ALIGNED(4)   = {(Callback)BMagic_NotingQuadDraw};
Callback     g_BMagicNotingQuadStepHandlers[3] ALIGNED(4)   = {(Callback)BMagic_NotingQuadPlace, (Callback)Effect_CountUpTimersByTwoNextStep, (Callback)BMagic_NotingQuadEnd};
Vec3S32      D_801EF9D0[3] ALIGNED(4)                       = {{0, 0, 0}, {0, 32768, 8388608}, {0, -32768, 16777216}};
BattleEffect D_801EF9F4[64] ALIGNED(4)                      = {{0}};
