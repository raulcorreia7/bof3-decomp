#include "magic151_03.h"

Callback g_BMagicAccessionDomeStepHandlers[6] = {BMagic_AccessionDomeStart, BMagic_AccessionDomeGrow, BMagic_AccessionDomeSpawnRays,
                                                 Effect_StepOnZeroTick,     BMagic_AccessionDomeDim,  BMagic_AccessionDomeEnd};
