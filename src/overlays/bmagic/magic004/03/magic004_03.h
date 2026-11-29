#ifndef OVERLAY_BMAGIC_MAGIC004_03_H
#define OVERLAY_BMAGIC_MAGIC004_03_H

/* The bmagic/magic004/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Magic004StepRoutines D_801EEC04;

#define MAGIC004_TASK_STEP_COUNT 4

typedef struct Magic004TaskStepRoutines {
    Callback steps[MAGIC004_TASK_STEP_COUNT];
} Magic004TaskStepRoutines;

extern Magic004TaskStepRoutines D_801EEC18;
extern u8                       D_801EFE10[];
extern u8                       D_801EFE11[];
extern u8                       D_801EFE12[];
extern u8                       D_801EFE34[];
extern u16                      D_801EFE40[];

/* D_801EFE60 */
extern Callback BMagic_StepRoutines[];

void func_801EF490(void);

#endif
