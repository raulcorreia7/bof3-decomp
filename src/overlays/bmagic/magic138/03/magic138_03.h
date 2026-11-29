#ifndef OVERLAY_BMAGIC_MAGIC138_03_H
#define OVERLAY_BMAGIC_MAGIC138_03_H

/* The bmagic/magic138/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define MAGIC138_STEP_COUNT 3

typedef struct Magic138StepRoutines {
    Callback steps[MAGIC138_STEP_COUNT];
} Magic138StepRoutines;

extern u16 g_BattleEffectPalette[256];

extern Magic138StepRoutines D_801EEC10;

extern Magic138StepRoutines D_801EEC1C;

#endif
