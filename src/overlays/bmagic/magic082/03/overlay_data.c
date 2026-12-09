#include "magic082_03.h"

GuestCallback D_801F0D28[6] ALIGNED(4) = {GUEST_CELL(Effect_CountDownAndStep),  GUEST_CELL(Effect_LaunchFromRing),
                                          GUEST_CELL(BMagic_SteroidsSpikeDrop), GUEST_CELL(BMagic_SteroidsSpikeBounce),
                                          GUEST_CELL(BMagic_BuffSpikeSpin),     GUEST_CELL(BMagic_BuffSpikeOrbit)};
