#ifndef OVERLAY_BMAGIC_MAGIC118_03_H
#define OVERLAY_BMAGIC_MAGIC118_03_H

/* The bmagic/magic118/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepRoutines5 D_801EEC04;
extern Callback      D_801EFCD4[];
extern Callback      g_BMagicBurnSpritesModeRoutines[];

/* func_801EF194 */
void BMagic_DrawBurnSprites(void);

/* func_801EF6BC */
void BMagic_DrawBurnFlameQuads(void);
/* func_801EFA1C */
void BMagic_DrawBurnFlameTris(void);

#endif
