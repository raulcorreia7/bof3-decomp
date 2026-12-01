#ifndef OVERLAY_BMAGIC_MAGIC059_03_H
#define OVERLAY_BMAGIC_MAGIC059_03_H

/* The bmagic/magic059/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The orbit angle cell the effect path keeps in the scratchpad. */
extern volatile s16 D_1F80000E;

extern u16 g_BattleEffectPalette[256];

/* The facing lookup that seeds the actor's effect timer. */
extern u32      D_801F065C[4];
extern Callback D_801F0670[];
/* D_801F0684 */
extern Callback g_BMagicTornadoMoteTaskHandlers[];

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F0694[];
#define BMAGIC_EFFECT_SLOTS D_801F0694
#define BMAGIC_EFFECT_COUNT 24
/* func_801EED0C */

void BMagic_TornadoStart(void);

/* func_801EF70C */

/* func_801F01A4 */

void BMagic_TornadoFunnelGrow(void);
void BMagic_TornadoHold_801EF570(void);
void BMagic_TornadoMoteTask(void);
void Effect_CountDownTimer(void);
void func_801EF224(void);

#endif
