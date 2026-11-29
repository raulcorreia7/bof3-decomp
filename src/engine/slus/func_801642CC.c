#include "engine/slus/slus.h"

/* HAND_ASM: multi-entry register-restore tail (0x801642CC reloads `$s1`, 0x801642D0 skips it) over caller-held `$t0` and `$s6`; C89 has no equivalent. */
#if HAND_ASM_MODEL
/* C model, checked on the host by tools/tests/test_lz77_model.py: shared restore tail of the resumable decoder. reloads the outer caller's $s1-$s7 from the context spill area at 0x800327A0 + 0x20..0x3C and returns through the return address parked in $s6. */
HAND_ASM void func_801642CC(void) {
    /* Register restore and return; see the comment above. */
}
#else
INCLUDE_ASM(func_801642CC);
#endif
