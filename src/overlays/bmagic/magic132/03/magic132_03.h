#ifndef OVERLAY_BMAGIC_MAGIC132_03_H
#define OVERLAY_BMAGIC_MAGIC132_03_H

/* The bmagic/magic132/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern StepHandlers5 D_801EEC04;
/* D_801EFD5C */
extern Callback      g_BMagicDoomBreathOrbRoutines[];
extern MagicModule   g_BMagicModule;

void func_801EF4A4(void);
/* func_801EF5B0 */
void BMagic_DoomBreathOrbDrawStream(void);

/* func_801EF914 */
void BMagic_DoomBreathOrbDrawGlow(void);

#endif
