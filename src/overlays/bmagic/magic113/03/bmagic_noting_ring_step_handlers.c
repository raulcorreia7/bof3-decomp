#include "magic113_03.h"

Callback g_BMagicEffectModeHandlers[4] = {BMagic_NotingRingUpdate, BMagic_NotingStarUpdate, BMagic_NotingWallUpdate, BMagic_NotingActorUpdate};

s32 g_BMagicNotingRingRadii[2] = {288, 304};

Callback g_BMagicNotingRingStepHandlers[3] = {BMagic_NotingRingGrow, BMagic_NotingRingHold, BMagic_NotingRingFade};

s8 g_BMagicNotingStarCorners[8] = {12, 3, 9, 0, 6, 12, 0, 0};

Callback g_BMagicNotingStarStepHandlers[3] = {BMagic_NotingStarGrow, BMagic_NotingStarHold, BMagic_NotingStarFade};

Callback g_BMagicNotingWallStepHandlers[3] = {BMagic_NotingWallRise, BMagic_NotingWallHold, BMagic_NotingWallFade};

Callback g_BMagicNotingActorStepHandlers[3] = {Effect_CountDownTimerStep, BMagic_NotingActorPlace, BMagic_NotingActorPlay};
