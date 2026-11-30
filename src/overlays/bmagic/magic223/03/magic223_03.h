#ifndef OVERLAY_BMAGIC_MAGIC223_03_H
#define OVERLAY_BMAGIC_MAGIC223_03_H

/* The bmagic/magic223/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s32 D_1F800004;

extern s32      D_1F800008;
extern s32      D_1F80000C;
extern Callback D_801EFC40[];
/* The four facing angle offsets the wind sway adds to the phase. */
extern s32      D_801EFC50[];

/* func_801EF1E8 */
void BMagic_TempestFlashDraw(void);

extern Callback     D_801EFC44[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EFC60[];
#define BMAGIC_EFFECT_SLOTS     D_801EFC60
#define BMAGIC_EFFECT_COUNT     64
#define BMAGIC_EFFECT_SLOT_STEP func_801EF3C0
extern StepRoutines3 D_801EEC04;
extern MagicModule   g_BMagicModule;
void                 func_801EF3C0(void);
/* func_801EF7A8 */
void                 BMagic_TempestGustDraw(void);

#endif
