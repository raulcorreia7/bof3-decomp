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
/* D_801EFE40 */
extern u16           g_BMagicThundrStrikeHitCues[];

/* D_801EFE60 */
extern Callback BMagic_StepHandlers[];
extern u8       g_BMagicThundrStrikePlaceAtActorStepHandlers[];

void BMagic_ThundrStrikeCopyPlay(void);
void Effect_End_801EFAD4(void);
void Effect_LowerTickerStepOnReady(void);
void Effect_SetDuration(void);

void BMagic_RunStep(void);
void BMagic_ThundrStrikeCopyRun(void);
void BMagic_ThundrStrikePlaceAtActor(void);
void Effect_StepWhileTickUnderTwo(void);
void func_801EFD84(void);

#endif
