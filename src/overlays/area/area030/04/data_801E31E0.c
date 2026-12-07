#include "area030_04.h"

/* 0x801E31E0 */
u8 D_801E31E0[4] = {0};

/* 0x801E31E4 */
u8 D_801E31E4[12] = {0};

/* 0x801E31F0 */
u8 D_801E31F0 __attribute__((aligned(4))) = 0;

/* 0x801E31F4 */
u8 D_801E31F4 __attribute__((aligned(4))) = 0;

/* 0x801E31F8 */
u8 D_801E31F8 __attribute__((aligned(4))) = 0;

/* 0x801E31FC */
u8 D_801E31FC __attribute__((aligned(4))) = 0;

/* 0x801E3200 */
u8 D_801E3200 __attribute__((aligned(4))) = 0;

/* 0x801E3204 */
/* D_801E3204 */
u8 g_FishingFullNoticeShown __attribute__((aligned(4))) = 0;

/* 0x801E3208 */
/* D_801E3208 */
u8 g_FishingHookedFish __attribute__((aligned(4))) = 0;

/* 0x801E320C */
/* D_801E320C */
FishingRod* g_FishingRodRow = 0;

/* 0x801E3210 */
/* D_801E3210 */
FishingTarget* g_FishingLureRow = 0;
