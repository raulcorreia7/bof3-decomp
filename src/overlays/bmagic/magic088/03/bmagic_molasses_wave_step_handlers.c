#include "magic088_03.h"

Callback g_BMagicMolassesWaveStepHandlers[4] = {Effect_CountDownTimerStep, Effect_CountUpAndStepAt32, BMagic_MolassesWaveWait, BMagic_MolassesWaveEnd};
