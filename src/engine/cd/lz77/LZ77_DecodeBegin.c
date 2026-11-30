#include "engine/slus/slus.h"

/* HAND_ASM: leaf with `$t0`-`$t2` allocation and `ori` addresses no profile reproduces. */
#if HAND_ASM_MODEL
/* C model, checked on the host by tools/tests/test_lz77_model.py: initialises the resumable stream decoder described by LZ77_DecodeStep. records the decompression destination, points the input cursor 6 bytes into the scratchpad (the first sector's stream starts after its 6-byte prefix. */
HAND_ASM void LZ77_DecodeBegin(u8* dest) {
    EMIDecodeContext* ctx;

    ctx             = D_800327A0;
    ctx->dest        = dest;
    ctx->src        = (u8*)(SCRATCH_PAD + 6);
    ctx->limit      = (u8*)(SCRATCH_PAD + SCRATCH_PAD_SIZE);
    ctx->copy_entry = (u8*)COPY_KERNEL_ENTRY;
    ctx->state      = 0;
    ctx->unk0C      = 0;
}
#else
INCLUDE_ASM(LZ77_DecodeBegin);
#endif
