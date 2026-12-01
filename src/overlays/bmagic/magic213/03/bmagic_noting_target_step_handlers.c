#include "magic213_03.h"

Callback g_BMagicNotingTargetStepHandlers[4] = {BMagic_NotingTargetStart, BMagic_NotingTargetFadeUp, BMagic_NotingTargetFadeDown, Effect_TickOnZeroTick};
Callback D_801EF8B4[3]                       = {BMagic_NotingSparkleDraw, BMagic_NotingSparklePlace, BMagic_NotingSparkleEnd};
