#include "magic118_03.h"

StepHandlers5 g_BMagicBurnStepHandlers = {{BMagic_SpawnBurnFlames, BMagic_ApplyBurnDamage, Effect_NextStepOnWorkLastTick, Effect_CountDownTimerNextStep, Effect_MarkDamagedOnZeroTick}};
