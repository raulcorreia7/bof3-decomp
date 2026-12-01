#include "magic013_03.h"

Callback g_BMagicEffectModeHandlers[1] = {BMagic_SnapWaveRun};

Callback g_BMagicSnapWaveHandlers[5] = {BMagic_SnapWaveStart, Effect_CountUpWorkByteAndStep, BMagic_SnapWaveBurst, BMagic_SnapWaveSwing, func_801EF484};

u8 D_801F03D4[8] = {0x10, 0x08, 0x00, 0x18, 0xF8, 0xFD, 0x1E, 0x80};

Callback D_801F03DC[2] = {BMagic_SnapSparkLaunch, func_801EFF88};
