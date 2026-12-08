#include "magic146_03.h"

Callback noting_data[3] ALIGNED(4) = {(Callback)BMagic_NotingStart, (Callback)Effect_NextStepOnZeroTick,
                                      (Callback)Effect_PlayOnce};
