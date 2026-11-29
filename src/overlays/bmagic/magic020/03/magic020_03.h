#ifndef OVERLAY_BMAGIC_MAGIC020_03_H
#define OVERLAY_BMAGIC_MAGIC020_03_H

/* The bmagic/magic020/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern BMagicEffectStepRoutines D_801EEC04;

#define MAGIC020_SECOND_STEP_COUNT 3

typedef struct Magic020SecondStepRoutines {
    Callback steps[MAGIC020_SECOND_STEP_COUNT];
} Magic020SecondStepRoutines;

#define MAGIC020_STEP_COUNT 8

typedef struct Magic020StepRoutines {
    Callback steps[MAGIC020_STEP_COUNT];
} Magic020StepRoutines;

extern Magic020StepRoutines       D_801EEC1C;
extern Magic020SecondStepRoutines D_801EEC3C;
extern u8                         D_801EFEC4[];

/* func_800AFB48 */
u32  Battle_CopyCellPalette(PartyMember* battler);
void func_801EFBA0(void);

void func_801EFD10(void);

void func_801EFD88(void);

#endif
