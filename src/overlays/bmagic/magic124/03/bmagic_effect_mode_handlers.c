#include "magic124_03.h"

Callback g_BMagicEffectModeHandlers[6]                   = {BMagic_ThundrBreathThunderBoltTask, BMagic_ThundrBreathThunderSparkUpdate, BMagic_ThundrBreathThunderBoltAim,
                                                            BMagic_ThundrBreathThunderBoltGrow, BMagic_ThundrBreathThunderBoltHold,    BMagic_ThundrBreathThunderBoltEnd};
Callback g_BMagicThundrBreathThunderSparkStepHandlers[3] = {BMagic_ThundrBreathThunderSparkStart, BMagic_ThundrBreathThunderSparkGrow, func_801F0368};
