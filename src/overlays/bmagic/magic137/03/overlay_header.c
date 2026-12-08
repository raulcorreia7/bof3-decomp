#include "magic137_03.h"

/* D_801EEC00 */
MagicModule                                               g_BMagicModule = {0x1A3, {{(Callback)BMagic_CoronaStart, (Callback)Effect_CountDownTimerCallSelector, (Callback)BMagic_CoronaEnd}}};
/* D_801EEC10 */
const BMagicBreathStepHandlers g_BMagicEffectStepHandlers ALIGNED(4)     = {{(Callback)BMagic_CoronaEnemyStart, (Callback)Effect_AddActor, (Callback)Effect_End}};
