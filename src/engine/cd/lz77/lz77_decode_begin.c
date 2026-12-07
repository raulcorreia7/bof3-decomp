#include "engine/slus/slus.h"

/* HAND_ASM: leaf with `$t0`-`$t2` allocation and `ori` addresses no profile reproduces. */
#if HAND_ASM_MODEL
/* C model, run by tools/tests/test_lz77_model.py. In: `$a0` destination. Out: the context D_800327A0 holds the destination, the input cursor 6 bytes into the scratchpad (past the entry prefix), the window end, the copy entry and a cleared state. */
/* func_80164028 */
HAND_ASM void LZ77_DecodeBegin(u8* dest) {
    EMIDecodeContext* ctx;

    ctx             = D_800327A0;
    ctx->dest       = dest;
    ctx->src        = (u8*)(SCRATCH_PAD + 6);
    ctx->limit      = (u8*)(SCRATCH_PAD + SCRATCH_PAD_SIZE);
    ctx->copy_entry = (u8*)COPY_KERNEL_ENTRY;
    ctx->state      = 0;
    ctx->unk_0C     = 0;
}
#else
INCLUDE_ASM(LZ77_DecodeBegin);
#endif
