#ifndef OVERLAY_BMAGIC_MAGIC020_03_H
#define OVERLAY_BMAGIC_MAGIC020_03_H

/* The bmagic/magic020/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers6 D_801EEC04;

/* D_801EEC1C */
extern StepHandlers8 g_BMagicDisembowelLeadStepHandlers;
/* D_801EEC3C */
extern StepHandlers3 g_BMagicDisembowelShadowStepHandlers;
extern u8            D_801EFEC4[];

/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* battler);

void BMagic_DisembowelLeadApproach(void);
void BMagic_DisembowelLeadBrighten(void);
void BMagic_DisembowelLeadStart(void);
void BMagic_DisembowelLeadWaitSlashes(void);
void BMagic_DisembowelShadowApproach(void);
void BMagic_DisembowelShadowStart(void);
void Effect_End(void);
void Effect_End_801EFAD4(void);
void func_801EF5A4(void);
void func_801EF678(void);
void func_801EF720(void);

void BMagic_DisembowelLeadRun(void);
void BMagic_DisembowelShadowRun(void);
void BMagic_DisembowelSlashRun(void);

#endif
