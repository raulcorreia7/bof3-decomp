#include "engine/slus/slus.h"

/* HAND_ASM: operands in `$s4`/`$s5`/`$t3`, and `jr $t7` enters a 12-byte-stride unrolled copy block; C89 cannot express the non-ABI entry or the computed resume. */
#if HAND_ASM_MODEL
/* C model, run by tools/tests/test_lz77_model.py. In: `$t3` dest, `$s5` src, `$s4` count. Out: count bytes copied forward one at a time, so an overlapping range repeats its pattern, and `$t3` advanced past them (returned here). */
/* func_801642F4 */
HAND_ASM u8* LZ77_CopyBytes(u8* dest, const u8* src, u32 count) {
    u32 n;

    while (count >= 32) {
        for (n = 0; n < 32; n++) {
            *dest++ = *src++;
        }
        count -= 32;
    }
    for (n = 0; n < count; n++) {
        *dest++ = *src++;
    }
    return dest;
}
#else
INCLUDE_ASM(LZ77_CopyBytes);
#endif
