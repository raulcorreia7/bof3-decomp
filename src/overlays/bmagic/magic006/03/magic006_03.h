#ifndef OVERLAY_BMAGIC_MAGIC006_03_H
#define OVERLAY_BMAGIC_MAGIC006_03_H

/* The bmagic/magic006/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800008;

/* D_801EEC04 */
extern const StepHandlers6 g_BMagicMindSwordBladeStepHandlers;
/* D_801EEC1C */
extern const StepHandlers3 g_BMagicMindSwordSparkStepHandlers;
/* D_801EEC28 */
extern const StepHandlers4 g_BMagicMindSwordFlashStepHandlers;
/* The outer radius of each blade BMagic_MindSwordBladeDrawLead draws, indexed by half its angle step. */
extern s16                 D_801F0A30[];

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void BMagic_MindSwordBladeAppear(void);
void BMagic_MindSwordBladeBurst(void);
void BMagic_MindSwordBladeFly(void);
void BMagic_MindSwordBladeSpin(void);
void BMagic_MindSwordFlashGrow(void);
void BMagic_MindSwordSparkGrow(void);
void BMagic_MindSwordSparkStart(void);
void Effect_CountDownTimer(void);
void Effect_NextStepOnLastTick(void);
void Effect_TickOnTimerZero(void);
void Effect_TickOnTimerZero_801F0684(void);
void func_801EF0B8(void);
void func_801F05A4(void);

#endif
