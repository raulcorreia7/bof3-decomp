#include "magic081_03.h"

StepHandlers4 g_BMagicRottenBreathStepHandlers = {{BMagic_RottenBreathStart, BMagic_RottenBreathWaitScript, BMagic_RottenBreathCloudSpawn, BMagic_RottenBreathEnd}};
StepHandlers3 D_801EEC14                       = {{BMagic_RottenBreathCloudStart, BMagic_RottenBreathCloudSpawnMotes, Effect_TickOnZeroTick}};
