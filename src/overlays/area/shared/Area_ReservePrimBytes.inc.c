/* Claims size bytes of the primitive arena and links them after the cell list tail of the grid row. */
/* func_801F3288 (area060), func_801F497C (area189) */
MATCH static void Area_ReservePrimBytes(u8 size) {
    u8* prim;

    prim = g_GfxPrimCursor;
    if (GFX_PRIM_BUFFER_LIMIT(g_GfxBufferIndex) > (prim + size)) {
        g_GfxPrimCursor = prim + size;
        setaddr(g_AreaCellPacketLists[AREA_RESERVE_PACKET_ROW][g_GfxBufferIndex + 4].tail, prim);
        g_AreaCellPacketLists[AREA_RESERVE_PACKET_ROW][g_GfxBufferIndex + 4].tail = (P_TAG*)prim;
    }
}
