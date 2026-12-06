#include "magic088_03.h"

Callback g_BMagicEffectModeHandlers[2] = {BMagic_MolassesFanUpdate, BMagic_MolassesWaveUpdate};

Callback g_BMagicMolassesFanStepHandlers[3] = {Effect_CountUpAndStep, Effect_StepWhileTickUnderTwo, Effect_TickOnTimerZero};

s32 D_801F003C[8] = {0, 0, 8, 8, 16, 16, 0, 0};

Callback g_BMagicMolassesWaveStepHandlers[4] = {Effect_CountDownTimerStep, Effect_CountUpAndStepAt32, BMagic_MolassesWaveWait, BMagic_MolassesWaveEnd};
