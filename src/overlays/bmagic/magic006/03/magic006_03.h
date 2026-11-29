#ifndef OVERLAY_BMAGIC_MAGIC006_03_H
#define OVERLAY_BMAGIC_MAGIC006_03_H

/* The bmagic/magic006/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16 D_1F800008;

extern StepRoutines6 D_801EEC04;
extern StepRoutines3 D_801EEC1C;
extern StepRoutines4 D_801EEC28;
/* The outer radius of each blade func_801EF478 draws, indexed by half its angle step. */
extern s16           D_801F0A30[];

void func_801EEC90(void);

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void func_801F0308(void);
void func_801F0790(void);

#endif
