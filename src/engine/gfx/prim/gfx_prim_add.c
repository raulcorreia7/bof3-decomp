/* The rectangle clear and the primitive add. */
#include "engine/slus/slus.h"

GFX_DEFINE_NATIVE_PRIM_ARENA();

/* Clears one rectangular display region. */
/* func_8014E564 */
MATCH void GFX_ClearRect(s16 x, s16 y, s16 width, s16 height) {
    RECT rect;

    setRECT(&rect, x, y, width, height);
    ClearImage(&rect, 0, 0, 0);
}

/* Appends the current prim to one OT head and advances the shared prim cursor when the requested byte count still fits in the active buffer. */
/* func_8014E5A0 */
MATCH void GFX_AddPrim(u32 ot_index, u32 prim_size) {
    u8* prim;
    u8  size;

    prim = g_GfxPrimCursor;
    size = prim_size;
    if (GFX_PRIM_BUFFER_LIMIT(g_GfxBufferIndex) > (prim + size)) {
        ot_index &= BYTE_MASK;
        Seam_ReturnIfOutOfBounds(ot_index, 8U);
        CatPrim(g_GfxOTHeads[ot_index], prim);
        g_GfxOTHeads[ot_index] = GFX_CURSOR(OT_TYPE);
        g_GfxPrimCursor += size;
    }
}
