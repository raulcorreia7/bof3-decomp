#ifndef OVERLAY_BMAGIC_MAGIC017_03_H
#define OVERLAY_BMAGIC_MAGIC017_03_H

/* The bmagic/magic017/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers10 D_801EEC10;

/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* record);

void BMagic_AstralWarpImageApproach(void);
void BMagic_AstralWarpImageBrighten(void);
void BMagic_AstralWarpImageDim(void);
void BMagic_AstralWarpImageLeap(void);
void BMagic_AstralWarpImageReturn(void);
void BMagic_AstralWarpImageScript(void);
void BMagic_AstralWarpImageStart(void);
void BMagic_AstralWarpImageStrike(void);
void Effect_End(void);
void func_801EF6EC(void);

void BMagic_AstralWarpImageRun(void);

#endif
