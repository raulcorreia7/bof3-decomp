#include "area008_13.h"

/* Countdown reload values: the handlers pick one with RANDOM_MASK(7) and RANDOM_MASK(3). */
/* D_801F4674 */
u8 g_AreaCueDelays[12]     = {3, 5, 7, 7, 9, 13, 7, 3, 5, 0, 0, 0};
/* D_801F4680 */
u8 g_AreaCooldownDelays[8] = {4, 10, 14, 10, 8, 0, 0, 0};
