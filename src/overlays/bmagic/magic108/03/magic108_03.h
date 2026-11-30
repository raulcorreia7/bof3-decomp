#ifndef OVERLAY_BMAGIC_MAGIC108_03_H
#define OVERLAY_BMAGIC_MAGIC108_03_H

/* The bmagic/magic108/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The four diamond corners RotTransPers4 projects. */

#define EFFECT_TICK_INCREMENT 8
#define EFFECT_TICK_LIMIT     0x80

/* func_800AF3A0 */
/* battle/15 defines this as func_800AF3A0(VECTOR, s16). */
void Battle_StepRangeToward(s32, s32, s32, s32, s32);

/* D_801EFC9C */
extern Callback    g_BMagicHypnotizeChildRoutines[];
extern MagicModule g_BMagicModule;

void func_801EF180(void);
/* func_801EF2D4 */
void BMagic_HypnotizeDrawRays(void);
void func_801EF5C0(void);
/* func_801EF6C0 */
void BMagic_HypnotizeDrawQuads(void);

#endif
