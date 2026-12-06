#ifndef OVERLAY_BMAGIC_MAGIC117_00_H
#define OVERLAY_BMAGIC_MAGIC117_00_H

/* The bmagic/magic117/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* Battle flag and the request hand-off these overlays toggle. */
extern StepHandlers4 D_801EEC04;

/* D_801EEC14 */
extern const StepHandlers4 g_BMagicRestTaskBStepHandlers;

void BMagic_RestLighten(void);
void Effect_PlayOnce_801EF344(void);
void Effect_StartPaletteFade(void);
void func_801EF0F8(void);

#endif
