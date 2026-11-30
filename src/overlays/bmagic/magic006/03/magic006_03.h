#ifndef OVERLAY_BMAGIC_MAGIC006_03_H
#define OVERLAY_BMAGIC_MAGIC006_03_H

/* The bmagic/magic006/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800008;

/* D_801EEC04 */
extern StepRoutines6 g_BMagicMindSwordBladeStepRoutines;
/* D_801EEC1C */
extern StepRoutines3 g_BMagicMindSwordSparkStepRoutines;
/* D_801EEC28 */
extern StepRoutines4 g_BMagicMindSwordFlashStepRoutines;
/* The outer radius of each blade BMagic_MindSwordBladeDrawLead draws, indexed by half its angle step. */
extern s16           D_801F0A30[];
extern MagicModule   g_BMagicModule;

/* func_801EEC90 */
void BMagic_MindSwordStart(void);

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

/* func_801F0308 */
void BMagic_MindSwordSparkDraw(void);
/* func_801F0790 */
void BMagic_MindSwordFlashDraw(void);

#endif
