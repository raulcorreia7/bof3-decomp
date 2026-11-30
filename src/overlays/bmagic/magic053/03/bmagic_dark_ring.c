/* magic053: code that recurs in other battle magic overlays. */
#include "magic053_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801EF7E0 */

#include "overlays/bmagic/shared/Effect_DrawShadedDisc.h"

#include "overlays/bmagic/shared/BMagic_DrawDarkRing.h"

/* func_801EFD50 */
MATCH void BMagic_DispatchEffectModeAt6(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeRoutines + 6), 1, g_Self);
}

/* BMagic_LavaburstRecordRun */
/* BMagic_LavaburstRecordRun */
/* func_801EFD94 */
MATCH void BMagic_LavaburstRecordRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(D_801F056C, BMagic_LavaburstRecordDraw);
}
