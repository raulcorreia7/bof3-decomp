/* magic053: code that recurs in other battle magic overlays. */
#include "magic053_03.h"

/* func_801EF7E0 */

#include "overlays/bmagic/shared/Effect_DrawShadedDisc.h"

#include "overlays/bmagic/shared/BMagic_DrawDarkRing.h"

/* func_801EFD50 */
MATCH void BMagic_DispatchEffectModeAt6(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 6), mode, g_Self);
}

/* BMagic_LavaburstRecordRun */
/* BMagic_LavaburstRecordRun */
/* func_801EFD94 */
MATCH static void BMagic_LavaburstRecordRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(D_801F056C, BMagic_LavaburstRecordDraw);
}

u8 D_801F0548[8] = {0x10, 0x50, 0x30, 0x00, 0x40, 0x70, 0x20, 0x60};

Callback g_BMagicEffectModeHandlers[1] = {BMagic_LavaburstChildUpdate};

Callback g_BMagicLavaburstChildStepHandlers[5] = {BMagic_LavaburstChildLaunch, BMagic_LavaburstChildRise, BMagic_LavaburstChildQuake, BMagic_LavaburstChildSettle, BMagic_LavaburstChildEnd};
