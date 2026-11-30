/* magic168: code that recurs in other battle magic overlays. */
#include "magic168_03.h"

#include "overlays/bmagic/shared/Effect_BrightenPalette.h"

/* Task mode 3: once fewer than EFFECT_SPARKLE_FEW_LEFT sparkles are alive, reloads the timer with 8 and advances header.mode. */
/* func_801EF158 */
MATCH static void Effect_SparkleWait(void) {
    BMagic_AdvanceEffectStep(EFFECT_SPARKLE_FEW_LEFT);
}

#include "overlays/bmagic/shared/Effect_FadePaletteOut.h"
