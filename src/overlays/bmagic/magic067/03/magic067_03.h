#ifndef OVERLAY_BMAGIC_MAGIC067_03_H
#define OVERLAY_BMAGIC_MAGIC067_03_H

/* The bmagic/magic067/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define MAGIC067_STEP_COUNT 5

typedef struct Magic067StepRoutines {
    Callback steps[MAGIC067_STEP_COUNT];
} Magic067StepRoutines;

#define MAGIC067_SECOND_STEP_COUNT 3

typedef struct Magic067SecondStepRoutines {
    Callback steps[MAGIC067_SECOND_STEP_COUNT];
} Magic067SecondStepRoutines;

extern Magic067StepRoutines       D_801EEC04;
extern Magic067SecondStepRoutines D_801EEC18;
extern Callback                   D_801F04C8[];
extern Callback                   D_801F04D8[];

/* func_801EF688 */
void Effect_SetFacingMatrix(void);
void func_801EF79C(void);
void func_801F00C4(void);

#endif
