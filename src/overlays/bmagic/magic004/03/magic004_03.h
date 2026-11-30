#ifndef OVERLAY_BMAGIC_MAGIC004_03_H
#define OVERLAY_BMAGIC_MAGIC004_03_H

/* The bmagic/magic004/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepRoutines5 D_801EEC04;

/* D_801EEC18 */
extern StepRoutines4 g_BMagicThundrStrikeCopyStepRoutines;
extern u8            D_801EFE10[];
/* D_801EFE11 */
extern u8            g_BMagicThundrStrikeTintStep2Routines[];
/* D_801EFE12 */
extern u8            g_BMagicThundrStrikeTintStep3Routines[];
extern u8            D_801EFE34[];
extern u16           D_801EFE40[];

/* D_801EFE60 */
extern Callback BMagic_StepRoutines[];
extern u16      g_BMagicThundrStrikeHitStepRoutines[];
extern u8       g_BMagicThundrStrikePlaceAtActorStepRoutines[];
extern u8       g_BMagicThundrStrikeTintStepRoutines[];

void func_801EF490(void);

#endif
