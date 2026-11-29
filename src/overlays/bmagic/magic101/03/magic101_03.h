#ifndef OVERLAY_BMAGIC_MAGIC101_03_H
#define OVERLAY_BMAGIC_MAGIC101_03_H

/* The bmagic/magic101/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepRoutines5 D_801EEC04;

extern u16      D_801EFCC0[];
extern u16      D_801EFCE0[];
extern Callback D_801EFCE8[];
/* func_801EF07C */
void            BMagic_TyphoonDrawFan(void);

/* func_801EF88C */
void BMagic_TyphoonSpiralDraw(void);

#endif
