/* magic071: code that recurs in other battle magic overlays. */
#include "magic071_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/bmagic/shared/Effect_BrightenPalette.h"

/* Task mode 3: once fewer than EFFECT_SPARKLE_FEW_LEFT sparkles are alive, reloads the timer with 8 and advances header.mode. */
/* func_801EF15C */
MATCH void Effect_SparkleWait(void) {
    BMagic_AdvanceEffectStep(EFFECT_SPARKLE_FEW_LEFT);
}

#include "overlays/bmagic/shared/Effect_FadePaletteOut.h"
