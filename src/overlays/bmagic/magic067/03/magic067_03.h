#ifndef OVERLAY_BMAGIC_MAGIC067_03_H
#define OVERLAY_BMAGIC_MAGIC067_03_H

/* The bmagic/magic067/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern StepRoutines5 g_BMagicChillStepRoutines;
extern StepRoutines3 D_801EEC18;
extern Callback      D_801F04C8[];
extern Callback      D_801F04D8[];
extern MagicModule   g_BMagicModule;

/* func_801EF688 */
void Effect_SetFacingMatrix(void);
void func_801EF79C(void);
/* func_801F00C4 */
void BMagic_ChillFlashDraw(void);

#endif
