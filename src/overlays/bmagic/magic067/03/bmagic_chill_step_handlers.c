#include "magic067_03.h"

StepHandlers5 g_BMagicChillStepHandlers = {{BMagic_ChillStart, Effect_CountDownTimerCallSelector, BMagic_ChillWaitChildren, BMagic_ChillSpawnMarks, Effect_StartOnZeroTick}};
StepHandlers3 D_801EEC18                = {{BMagic_ChillEnemyStart, Effect_AddActor, Effect_End}};
