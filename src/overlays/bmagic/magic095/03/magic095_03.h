#ifndef OVERLAY_BMAGIC_MAGIC095_03_H
#define OVERLAY_BMAGIC_MAGIC095_03_H

/* The bmagic/magic095/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Callback    D_801EEC04[];
extern Callback    D_801F0654[];
extern s8          D_801F065C[];
extern MagicModule g_BMagicModule;

/* func_801EF1FC */

void BMagic_IceblastDrawSpires(void);

/* func_801EF804 */

void BMagic_IceblastDrawSpiresInner(void);

/* func_801EFDDC */

void BMagic_IceblastDrawDisc(void);

/* func_801F012C */

void BMagic_IceblastIceShardDraw(void);

#endif
