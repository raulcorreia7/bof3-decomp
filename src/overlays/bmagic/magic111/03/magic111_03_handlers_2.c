#include "magic111_03.h"

Callback g_BMagicEffectModeHandlers[3] = {func_801EF03C, func_801EF158, func_801EF7F8};

Callback D_801EFAA8[4] = {func_801EF1D4, Effect_CountUpAndStep, Effect_CountDownAndStep, Effect_TickOnTimerZero};
Callback D_801EFAB8[3] = {func_801EF870, Effect_CountUpByTwoAndStep, Effect_TickOnTimerZero_801EF914};
