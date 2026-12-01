#include "magic013_03.h"

Callback g_BMagicSnapWaveHandlers[5] = {BMagic_SnapWaveStart, Effect_CountUpWorkByteAndStep, BMagic_SnapWaveBurst, BMagic_SnapWaveSwing, func_801EF484};
