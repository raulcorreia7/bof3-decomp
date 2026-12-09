#include "magic146_03.h"

GuestCallback noting_data[3] ALIGNED(4) = {GUEST_CELL(BMagic_NotingStart), GUEST_CELL(Effect_NextStepOnZeroTick),
                                           GUEST_CELL(Effect_PlayOnce)};
