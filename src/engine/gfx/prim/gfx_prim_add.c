/* The rectangle clear and the primitive add. */
#include "engine/slus/slus.h"

/* Clears one rectangular display region. */
MATCH void GFX_ClearRect(s16 x, s16 y, s16 width, s16 height) {
    RECT rect;

    setRECT(&rect, x, y, width, height);
    ClearImage(&rect, 0, 0, 0);
}

/* Appends the current primitive to one OT head and advances the shared primitive cursor when the requested byte count still fits in the active buffer. */
MATCH void GFX_AddPrim(u32 ot_index, u32 primitive_size) {
    u8* primitive;
    u8  size;

    primitive = g_GfxPrimCursor;
    size      = primitive_size;
    if ((u8*)(g_GfxBufferIndex * 0x9000 + PRIM_ARENA_BASE) > (primitive + size)) {
        ot_index &= BYTE_MASK;
        CatPrim(g_GfxOtHeads[ot_index], primitive);
        g_GfxOtHeads[ot_index] = (u32*)g_GfxPrimCursor;
        g_GfxPrimCursor += size;
    }
}
