#include "engine/slus/slus.h"

/* Hand-written assembly: operands in `$s4`/`$s5`/`$t3`, and `jr $t7` enters a 12-byte-stride unrolled copy block; C89 cannot express the non-ABI entry or the computed resume. */
#if USE_ASM
INCLUDE_ASM(LZ77_CopyBytes);
#else
/* C model, run by tools/tests/test_lz77_model.py. In: `$t3` dest, `$s5` src, `$s4` count. Out: count bytes copied forward one at a time, so an overlapping range repeats its pattern, and `$t3` advanced past them (returned here). */
/* func_801642F4 */
u8* LZ77_CopyBytes(u8* dest, const u8* src, u32 count) {
    uptr dest_addr;
    uptr src_addr;
    uptr dist;
    u32  copied;
    u32  remaining;
    u32  chunk;

    if (count == 0) {
        return dest;
    }

    dest_addr = (uptr)dest;
    src_addr  = (uptr)src;

    /* Fast path: non-overlapping forward or backward copy (all literals + non-overlapping matches). */
    if (src_addr >= dest_addr) {
        if (src_addr == dest_addr) {
            return dest + count;
        }
        if (src_addr - dest_addr >= (uptr)count) {
            memcpy(dest, src, (size_t)count);
            return dest + count;
        }
        memmove(dest, (u8*)src, count);
        return dest + count;
    }

    dist = dest_addr - src_addr;
    if (dist >= (uptr)count) {
        memcpy(dest, src, (size_t)count);
        return dest + count;
    }

    /* Fast path: 1-byte RLE fill (common in PS1 sprite/map LZ77 streams). */
    if (dist == 1) {
        memset(dest, *src, count);
        return dest + count;
    }

    /* Overlapping back-reference (2 <= dist < count): repeated doubling preserves exact PS1 forward-copy repeat semantics. */
    copied = (u32)dist;
    memcpy(dest, src, (size_t)copied);

    while (copied < count) {
        remaining = count - copied;
        chunk     = (remaining < copied) ? remaining : copied;
        memcpy(dest + copied, dest, (size_t)chunk);
        copied += chunk;
    }

    return dest + count;
}
#endif
