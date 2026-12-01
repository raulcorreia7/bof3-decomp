#include "magic009_03.h"

Callback g_BMagicEffectModeHandlers[2] = {func_801EF120, BMagic_ChlorineCopyTask};

Callback D_801EF8A4[3] = {BMagic_ChlorineCloudStart, Effect_CountUpTimersByTwoNextStep, Effect_CountDownTimer};
