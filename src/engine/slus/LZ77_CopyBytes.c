#include "engine/slus/slus.h"

/* HAND_ASM: operands in `$s4`/`$s5`/`$t3`, and `jr $t7` enters a 12-byte-stride unrolled copy block; C89 cannot express the non-ABI entry or the computed resume. */
#if HAND_ASM_MODEL
/* C model, checked on the host by tools/tests/test_lz77_model.py: stream copy kernel. copies count bytes forward, byte by byte, from src to dest, so an overlapping range replicates the back-reference pattern, and returns the advanced destination. */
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
