#ifndef OVERLAY_BMAGIC_MAGIC040_03_H
#define OVERLAY_BMAGIC_MAGIC040_03_H

/* The bmagic/magic040/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define MAGIC040_STEP_COUNT 4

typedef struct Magic040StepRoutines {
    Callback steps[MAGIC040_STEP_COUNT];
} Magic040StepRoutines;

extern Magic040StepRoutines D_801EEC10;
extern Pos2                 D_801EFC74[][2];
extern Pos2                 D_801EFCCC[][2];
extern u8                   D_801EFD24[];

void func_801EF430(void* task);
void BMagic_DrawShrinkingRing(void);
void func_801EF600(u8 start, u16 radius);

#endif
