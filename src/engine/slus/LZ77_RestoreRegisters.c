#include "engine/slus/slus.h"

/* HAND_ASM: multi-entry register-restore tail (0x801642CC reloads `$s1`, 0x801642D0 skips it) over caller-held `$t0` and `$s6`; C89 has no equivalent. */
#if HAND_ASM_MODEL
/* C model, no C caller. In: `$t0` context. Out: `$s0`-`$s7` reloaded from the spill words at context + 0x20; the decoder model saves nothing, so C has nothing to restore. */
/* func_801642CC */
HAND_ASM static void LZ77_RestoreRegisters(void) {
    /* nothing to restore: the model never spills `$s0`-`$s7` */
}
#else
INCLUDE_ASM(LZ77_RestoreRegisters);
#endif
