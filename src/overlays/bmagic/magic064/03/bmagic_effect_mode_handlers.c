#include "magic064_03.h"

/* D_801F1394 */
Callback g_BMagicEffectModeHandlers[4] = {Effect_ClearTimerNextStep, BMagic_WeretigerDimDown, BMagic_WeretigerDimWaitOwner, BMagic_WeretigerDimUp};

Vec2U16 D_801F13A4[4] = {{0x0000, 0x0000}, {0x0000, 0x0050}, {0x0058, 0x0000}, {0x0058, 0x0050}};

Magic064Ring D_801F13B4[192] = {0};

Magic064Ring* D_801F28B4 = 0;
