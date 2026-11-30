#ifndef OVERLAY_BMAGIC_MAGIC020_03_H
#define OVERLAY_BMAGIC_MAGIC020_03_H

/* The bmagic/magic020/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers6 D_801EEC04;

/* D_801EEC1C */
extern StepHandlers8 g_BMagicDisembowelLeadStepRoutines;
/* D_801EEC3C */
extern StepHandlers3 g_BMagicDisembowelShadowStepRoutines;
extern u8            D_801EFEC4[];
extern MagicModule   g_BMagicModule;

/* func_800AFB48 */
u32  Battle_CopyCellPalette(PartyMember* battler);
/* func_801EFBA0 */
void BMagic_DisembowelSlashStart(void);

void func_801EFD10(void);

void func_801EFD88(void);

#endif
