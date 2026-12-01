#include "magic064_03.h"

Callback g_BMagicEffectModeHandlers[4] = {Effect_ClearTimerNextStep, BMagic_WeretigerDimDown, BMagic_WeretigerDimWaitOwner, BMagic_WeretigerDimUp};

Vec2U16 D_801F13A4[4] = {{0x0000, 0x0000}, {0x0000, 0x0050}, {0x0058, 0x0000}, {0x0058, 0x0050}};
