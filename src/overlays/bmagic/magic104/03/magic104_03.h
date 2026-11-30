#ifndef OVERLAY_BMAGIC_MAGIC104_03_H
#define OVERLAY_BMAGIC_MAGIC104_03_H

/* The bmagic/magic104/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers4 D_801EEC04;

/* The x and y offset of each of the eight spawned effects. */
extern Offset2     D_801F08A8[];
/* D_801F08F0 */
extern Callback    g_BMagicSiroccoWhirlRoutines[];
/* The step handlers the draw step dispatches. */
/* D_801F0900 */
extern Callback    g_BMagicSiroccoBurstRoutines[];
extern MagicModule g_BMagicModule;

/* func_801EF370 */
void BMagic_SiroccoDrawFunnel(void);
void func_801EFA54(void);
/* func_801EFB2C */
void BMagic_SiroccoDrawDisc(void);
/* func_801EFE34 */
void BMagic_SiroccoDrawRing(void);
/* func_801F03C4 */
void BMagic_SiroccoDrawSphere(void);

#endif
