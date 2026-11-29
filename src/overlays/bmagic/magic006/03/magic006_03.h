#ifndef OVERLAY_BMAGIC_MAGIC006_03_H
#define OVERLAY_BMAGIC_MAGIC006_03_H

/* The bmagic/magic006/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800008;

extern BMagicEffectStepRoutines D_801EEC04;
/* The outer radius of each blade func_801EF478 draws, indexed by half its angle step. */
extern s16                      D_801F0A30[];

#define MAGIC006_STEP_COUNT 3

typedef struct Magic006StepRoutines {
    Callback steps[MAGIC006_STEP_COUNT];
} Magic006StepRoutines;

#define MAGIC006_SECOND_STEP_COUNT 4

typedef struct Magic006SecondStepRoutines {
    Callback steps[MAGIC006_SECOND_STEP_COUNT];
} Magic006SecondStepRoutines;

extern Magic006StepRoutines D_801EEC1C;

extern Magic006SecondStepRoutines D_801EEC28;

void func_801EEC90(void);

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void func_801F0308(void);
void func_801F0790(void);

#endif
