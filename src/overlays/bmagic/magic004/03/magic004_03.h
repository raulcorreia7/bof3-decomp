#ifndef OVERLAY_BMAGIC_MAGIC004_03_H
#define OVERLAY_BMAGIC_MAGIC004_03_H

/* The bmagic/magic004/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers5 D_801EEC04;

/* D_801EEC18 */
extern StepHandlers4 g_BMagicThundrStrikeCopyStepHandlers;
extern u8            D_801EFE10[];
extern u8            D_801EFE11[];
extern u8            D_801EFE12[];
extern u8            D_801EFE34[];
extern u16           D_801EFE40[];

/* D_801EFE60 */
extern Callback    BMagic_StepHandlers[];
extern u16         g_BMagicThundrStrikeHitStepHandlers[];
extern u8          g_BMagicThundrStrikePlaceAtActorStepHandlers[];
extern MagicModule g_BMagicModule;

void func_801EF490(void);

#endif
