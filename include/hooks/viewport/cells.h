#ifndef HOOKS_VIEWPORT_CELLS_H
#define HOOKS_VIEWPORT_CELLS_H

#include "hooks/viewport/cull.h"
#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

#if TARGET_PSX || !DECOMP_FEATURE_WIDESCREEN

  #define VIEWPORT_CELL_PACKETS         g_AreaCellPackets
  #define VIEWPORT_CELL_PACKET_COUNT    g_AreaCellPacketCount
  #define VIEWPORT_CELL_PACKET_CAPACITY 256U
  #define VIEWPORT_PACKET_INDEX_TYPE    u8
  #define VIEWPORT_RESET_CELL_PACKETS() (g_AreaCellPacketCount = 0)
  #define VIEWPORT_EMIT_CELL_PACKET(idx, value) \
      do {                                      \
          (idx) = g_AreaCellPacketCount;        \
          g_AreaCellPacketCount += 1;           \
          g_AreaCellPackets[idx] = (value);     \
      } while (0)
  #define VIEWPORT_DRAW_EXTENDED_CELLS()          ((void)0)
  #define VIEWPORT_PREPARE_EXTENDED_RECORDS()     ((void)0)
  #define VIEWPORT_DRAW_EXTENDED_RECORDS_SLICE(s) ((void)0)
  #define VIEWPORT_DRAW_EXTENDED_RECORDS()        ((void)0)
  #define VIEWPORT_CELL_STORAGE_DEFINE()          typedef int DecompWs_CellStorageGuard_t
  #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                         \
      do {                                                                                                \
          (cell)->prim_slot |= Area_CellUpload((cell)->tile_x, (cell)->tile_y, (prim), g_GfxBufferIndex); \
          (value) = 1;                                                                                    \
          if (g_GfxBufferIndex == 0) {                                                                    \
              (value) = 2;                                                                                \
          }                                                                                               \
          (prim)[0].pad1 = (value);                                                                       \
      } while (0)

#else /* native widescreen */

  #define VIEWPORT_EXT_CELL_CAPACITY    16384
  #define VIEWPORT_EXT_SLICE_CAPACITY   128

/* Defined in native/viewport_cells.c under !TARGET_PSX && DECOMP_FEATURE_WIDESCREEN. */
extern u32  g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];
extern u16  g_AreaWsCellPacketCount;
extern void Area_CellDrawExtendedRing(void);
extern void Area_PrepareExtendedRecords(void);
extern void Area_DrawExtendedRecordsSlice(s32 scene);
extern void Area_DrawExtendedRecords(void);

  #define VIEWPORT_CELL_PACKETS         g_AreaWsCellPackets
  #define VIEWPORT_CELL_PACKET_COUNT    g_AreaWsCellPacketCount
  #define VIEWPORT_CELL_PACKET_CAPACITY VIEWPORT_CELL_CAPACITY
  #define VIEWPORT_PACKET_INDEX_TYPE    u16
  #define VIEWPORT_RESET_CELL_PACKETS() (g_AreaWsCellPacketCount = 0)

SEAM_HELPER static inline u16 DecompWs_EmitCellPacket(u32* packets, u16* count, u16 capacity, u32 value) {
    u16 idx = *count;

    if (idx < capacity) {
        *count       = (u16)(idx + 1u);
        packets[idx] = value;
    }
    return idx;
}

  #define VIEWPORT_EMIT_CELL_PACKET(idx, value)                                                                      \
      ((idx) = DecompWs_EmitCellPacket(g_AreaWsCellPackets, &g_AreaWsCellPacketCount, VIEWPORT_CELL_PACKET_CAPACITY, \
                                       (value)))
  #define VIEWPORT_DRAW_EXTENDED_CELLS()          Area_CellDrawExtendedRing()
  #define VIEWPORT_PREPARE_EXTENDED_RECORDS()     Area_PrepareExtendedRecords()
  #define VIEWPORT_DRAW_EXTENDED_RECORDS_SLICE(s) Area_DrawExtendedRecordsSlice((s))
  #define VIEWPORT_DRAW_EXTENDED_RECORDS()        Area_DrawExtendedRecords()
  #define VIEWPORT_CELL_STORAGE_DEFINE()          typedef int DecompWs_CellStorageGuard_t

  #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                                     \
      do {                                                                                                            \
          AreaCell* ws_cell__ = (cell);                                                                               \
          POLY_FT4* ws_prim__ = (prim);                                                                               \
          ws_cell__->prim_slot |= Area_CellUpload(ws_cell__->tile_x, ws_cell__->tile_y, ws_prim__, g_GfxBufferIndex); \
          Area_CellUpload(ws_cell__->tile_x, ws_cell__->tile_y, ws_prim__, g_GfxBufferIndex ^ 1);                     \
          ws_prim__[0].pad1 = 0;                                                                                      \
      } while (0)

/* Exact mathematical floor division by 2 for signed tile-ring offsets. */
SEAM_HELPER static inline s32 DecompWs_FloorDiv2(s32 n) {
    return (n < 0) ? ((n - 1) / 2) : (n / 2);
}

SEAM_HELPER static inline s32 DecompWs_ExtTileX(s32 origin_x, s32 px, s32 py) {
    return origin_x + DecompWs_FloorDiv2(px + 1) + py;
}

SEAM_HELPER static inline s32 DecompWs_ExtTileY(s32 origin_y, s32 px, s32 py) {
    return origin_y + DecompWs_FloorDiv2(px) - py;
}

SEAM_HELPER static inline s32 DecompWs_ExtPadCols(s32 margin, int rotated) {
    s32 pad = margin > 0 ? ((margin + 15) / 16) + 4 : 0;
    if (rotated && pad < 16) {
        pad = 16;
    }
    return pad > 28 ? 28 : pad;
}

SEAM_HELPER static inline s32 DecompWs_ExtPadRows(s32 margin, int rotated) {
    s32 pad = margin > 0 ? ((margin + 11) / 12) + 6 : 0;
    if (rotated && pad < 28) {
        pad = 28;
    }
    return pad > 48 ? 48 : pad;
}

SEAM_HELPER static inline int DecompWs_InMainRingCell(s32 raw_row, s32 col, s32 grid_row, s32 col_offset) {
    if (raw_row < 0 || raw_row >= 55) {
        return 0;
    }
    if (col_offset <= 0) {
        return col >= 0 && col < 28;
    }
    {
        s32 parity = ((grid_row + raw_row + 1) ^ 1) & 1;
        return col >= (col_offset + parity) && col < (28 - col_offset + parity);
    }
}

SEAM_HELPER static inline int DecompWs_InExtBandInset(s32 raw_row, s32 col, s32 pad_r, s32 pad_c, s32 inset) {
    if (inset < 0) {
        inset = 0;
    }
    if (raw_row >= 0 && raw_row < 55 && col >= inset && col < 28 - inset) {
        return 0;
    }
    return raw_row >= -pad_r && raw_row <= 55 + pad_r && col >= -pad_c && col <= 27 + pad_c;
}

SEAM_HELPER static inline int DecompWs_InExtBand(s32 raw_row, s32 col, s32 pad_r, s32 pad_c) {
    return DecompWs_InExtBandInset(raw_row, col, pad_r, pad_c, 0);
}

#endif /* native widescreen */

#endif /* HOOKS_VIEWPORT_CELLS_H */
