#ifndef OVERLAY_BMAGIC_MAGIC041_03_H
#define OVERLAY_BMAGIC_MAGIC041_03_H

/* The bmagic/magic041/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern BMagicEffectStepRoutines D_801EEC04;

#define MAGIC041_STEP_COUNT 3

typedef struct Magic041StepRoutines {
    Callback steps[MAGIC041_STEP_COUNT];
} Magic041StepRoutines;

#define MAGIC041_SECOND_STEP_COUNT 4

typedef struct Magic041SecondStepRoutines {
    Callback steps[MAGIC041_SECOND_STEP_COUNT];
} Magic041SecondStepRoutines;

extern Magic041StepRoutines D_801EEC1C;

extern Magic041SecondStepRoutines D_801EEC28;

void func_801EF670(void);

#endif
