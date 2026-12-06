#ifndef OVERLAY_BMAGIC_MAGIC009_03_H
#define OVERLAY_BMAGIC_MAGIC009_03_H

/* The bmagic/magic009/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The timer reloads from the second table. */
#define EFFECT_TIMER_RELOAD func_800B0058

extern StepHandlers5 D_801EEC04;

/* D_801EEC18 */
extern const StepHandlers4 g_BMagicChlorineCopyStepHandlers;
extern Callback            D_801EF8A4[];
/* The per-ticker position offset BMagic_ChlorineCloudStart adds to the selected actor. */
extern Vec3S32             D_801EF8B0[];

void BMagic_ChlorineCopyPlay(void);
void Effect_End(void);
void Effect_SetDuration(void);
void func_801EF814(void);
void BMagic_ChlorineCloudStart(void);
void Effect_CountDownTimer(void);
void Effect_CountUpTimersByTwoNextStep(void);

void BMagic_ChlorineCopyTask(void);
void func_801EF120(void);

#endif
