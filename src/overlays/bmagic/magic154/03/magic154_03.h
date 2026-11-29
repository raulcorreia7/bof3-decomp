#ifndef OVERLAY_BMAGIC_MAGIC154_03_H
#define OVERLAY_BMAGIC_MAGIC154_03_H

/* The bmagic/magic154/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Magic065StepRoutines D_801EEC04;

#define MAGIC154_STEP_COUNT 4

typedef struct Magic154StepRoutines {
    Callback steps[MAGIC154_STEP_COUNT];
} Magic154StepRoutines;

extern Magic154StepRoutines D_801EEC14;

#endif
