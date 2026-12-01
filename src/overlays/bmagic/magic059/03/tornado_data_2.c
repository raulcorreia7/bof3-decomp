#include "magic059_03.h"

u32 D_801F065C[4] = {0x00000080, 0x00000040, 0x00000000, 0x000000C0};

Callback g_BMagicEffectModeHandlers[6] = {func_801EF224, func_801EF4C4, BMagic_TornadoFunnelGrow, BMagic_TornadoHold_801EF570, Effect_CountDownTimer, BMagic_TornadoMoteTask};
