#ifndef OVERLAY_BMAGIC_MAGIC138_03_H
#define OVERLAY_BMAGIC_MAGIC138_03_H

/* The bmagic/magic138/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u16 g_BattleEffectPalette[256];

/* D_801EEC10 */
extern const StepHandlers3 g_BMagicMainCannonShellStepHandlers;

/* D_801EEC1C */
extern const StepHandlers3 g_BMagicMainCannonBlastStepHandlers;

void BMagic_MainCannonBlastStart(void);
void BMagic_MainCannonShellAim(void);
void BMagic_MainCannonShellFly(void);
void Effect_End(void);
void Effect_TickDownAndClear(void);
void func_801EF6A4(void);

#endif
