#ifndef OVERLAY_BMAGIC_MAGIC006_03_H
#define OVERLAY_BMAGIC_MAGIC006_03_H

/* The bmagic/magic006/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800008;

/* D_801EEC04 */
/* D_801EEC1C */
/* D_801EEC28 */
/* The outer radius of each blade BMagic_MindSwordBladeDrawLead draws, indexed by half its angle step. */
extern s16 D_801F0A30[];

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void Effect_NextStepOnLastTick(void);
void Effect_TickOnTimerZero(void);

#endif
