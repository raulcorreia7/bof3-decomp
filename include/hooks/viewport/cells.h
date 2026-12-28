#ifndef HOOKS_VIEWPORT_CELLS_H
#define HOOKS_VIEWPORT_CELLS_H

#include "hooks/viewport/cull.h"
#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

#if TARGET_PSX || !DECOMP_FEATURE_WIDESCREEN

  #define VIEWPORT_DESERT_SPAN(side)
  #define VIEWPORT_DESERT_FIRST  0
  #define VIEWPORT_DESERT_END(n) (n)
  #define VIEWPORT_RING_SOURCE()
  #define VIEWPORT_WALL_ROW(row, limit)
  #define VIEWPORT_EAST_WALL_LIST(bank, cell)  ((bank) + ((((cell)->prim_slot >> 12) & 2) ^ 2))
  #define VIEWPORT_SOUTH_WALL_LIST(bank, cell) ((bank) + ((((cell)->prim_slot >> 11) & 2) ^ 2))
  #define VIEWPORT_RING_CELLS                  AREA_MAP_CELLS
  #define VIEWPORT_CELL_PACKETS                g_AreaCellPackets
  #define VIEWPORT_CELL_PACKET_COUNT           g_AreaCellPacketCount
  #define VIEWPORT_CELL_PACKET_CAPACITY        256U
  #define VIEWPORT_PACKET_INDEX_TYPE           u8
  #define VIEWPORT_RESET_CELL_PACKETS()        (g_AreaCellPacketCount = 0)
  #define VIEWPORT_EMIT_CELL_PACKET(idx, value) \
      (idx) = g_AreaCellPacketCount;            \
      g_AreaCellPacketCount += 1;               \
      g_AreaCellPackets[idx] = (value)
  #define VIEWPORT_DRAW_EXTENDED_CELLS(limit)     ((void)0)
  #define VIEWPORT_PREPARE_EXTENDED_RECORDS()     ((void)0)
  #define VIEWPORT_DRAW_EXTENDED_RECORDS_SLICE(s) ((void)0)
  #define VIEWPORT_DRAW_EXTENDED_RECORDS()        ((void)0)
  #define VIEWPORT_INVALIDATE_CELL_CACHE()        ((void)0)
  #define VIEWPORT_CELL_STORAGE_DEFINE()          typedef int DecompWs_CellStorageGuard_t
  #if TARGET_PSX
    #define VIEWPORT_SORT_CELL_PACKETS() ((void)0)
  #else
PORT_HELPER static inline void DecompWs_InsertionSortPackets(u32* packets, s32 count) {
    s32 i;

    for (i = 1; i < count; i++) {
        u32 key    = packets[i];
        u32 key_hi = key >> 16;
        s32 j      = i - 1;

        while (j >= 0 && (packets[j] >> 16) > key_hi) {
            packets[j + 1] = packets[j];
            j--;
        }
        packets[j + 1] = key;
    }
}

    #define VIEWPORT_SORT_CELL_PACKETS()                                                           \
        do {                                                                                       \
            DecompWs_InsertionSortPackets(VIEWPORT_CELL_PACKETS, (s32)VIEWPORT_CELL_PACKET_COUNT); \
            return;                                                                                \
        } while (0)
  #endif
  #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                     \
      (cell)->prim_slot |= Area_CellUpload((cell)->tile_x, (cell)->tile_y, (prim), g_GfxBufferIndex); \
      (value) = 1;                                                                                    \
      if (g_GfxBufferIndex == 0) {                                                                    \
          (value) = 2;                                                                                \
      }                                                                                               \
      (prim)[0].pad1 = (value)

#else /* native widescreen */

  #define VIEWPORT_EXT_CELL_CAPACITY  16384
  #define VIEWPORT_EXT_SLICE_CAPACITY 128

/* Defined in native/viewport_cells.c under !TARGET_PSX && DECOMP_FEATURE_WIDESCREEN. */
extern u32   g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];
extern u16   g_AreaWsCellPacketCount;
extern void* Viewport_RingSurface(void);
extern void  Area_CellDrawExtendedRing(s32 depth_threshold);
extern void  Area_PrepareExtendedRecords(void);
extern void  Area_DrawExtendedRecordsSlice(s32 scene);
extern void  Area_DrawExtendedRecords(void);
extern void  Viewport_InvalidateCellCache(void);
  #if defined(GFX_BUFFER_COUNT)
extern POLY_FT4 (*Area_GetExtendedPrims(void))[GFX_BUFFER_COUNT];
  #endif

/* The desert scans along the compass heading. A diagonal stride spans two
 * ground axes. Keep all 44 or 56 rows in the original depth buckets. */
PORT_HELPER static inline s32 DecompWs_DesertPad(s32 margin, s32 cardinal) {
    const s32 pitch = cardinal ? 18 : 24;
    const s32 added = (margin + pitch - 1) / pitch;
    const s32 limit = cardinal ? 21 : 16;
    return added < limit ? added : limit;
}

  #define VIEWPORT_DESERT_SPAN(side) const s32 ws_desert_pad = DecompWs_DesertPad(VIEWPORT_MAX_MARGIN(), (side))
  #define VIEWPORT_DESERT_FIRST      (-ws_desert_pad)
  #define VIEWPORT_DESERT_END(n)     ((n) + ws_desert_pad)

/* Only a step from a foreground rim onto ordinary terrain crosses the
 * battle layer boundary. Continuous caps hide the void and nearby rooms. */
PORT_HELPER static inline int DecompWs_SteppedEdge(const u32* entries, const u16* grid, s32 width, s32 height, s32 x,
                                                   s32 y, int south) {
    const s32  across    = south ? width : 1;
    const s32  along     = south ? 1 : width;
    s32        remaining = south ? width - x - 1 : height - y - 1;
    const u16* tile;

    /* Both the adjacent face and the next step must belong to this grid. */
    if (x < 0 || y < 0 || x >= width - 1 || y >= height - 1) {
        return 0;
    }
    tile = grid + y * width + x;
    if (tile[across] != 0) {
        return 0;
    }
    while (remaining-- > 0) {
        tile += along;
        if (!tile[0]) {
            break;
        }
        if (tile[across]) {
            const u32 foreground = 1u << 30;
            return !(entries[tile[0]] & foreground) && (entries[tile[across]] & foreground);
        }
    }
    return 0;
}

/* The battle layer draws after all terrain. A backdrop wall at a step belongs
 * in its terrain row so nearer floors cover it. Sculpted heights in an empty
 * cell still support an authored platform. */
PORT_HELPER static inline s32 DecompWs_WallList(s32 bank, s32 flags, s32 shift, int step, const s8* heights) {
    if (step && heights[0] == heights[1] && heights[0] == heights[2] && heights[0] == heights[3]) {
        return bank;
    }
    return bank + (((flags >> shift) & 2) ^ 2);
}

  #define VIEWPORT_RING_SOURCE()                                                                               \
      AreaCellCorners* ws_surface      = (AreaCellCorners*)Viewport_RingSurface();                             \
      const int        ws_battle_edges = g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE && VIEWPORT_MAX_MARGIN() > 0
  #define VIEWPORT_WALL_ROW(row, limit) const int ws_backdrop = ws_battle_edges && (row) <= (limit)
  #define VIEWPORT_EAST_WALL_LIST(bank, cell)                                                                       \
      DecompWs_WallList((bank), (cell)->prim_slot, 12,                                                              \
                        ws_backdrop&& DecompWs_SteppedEdge(AREA_MAP_TILES, AREA_MAP_GRID, AREA_MAP_BUNDLE->width,   \
                                                           AREA_MAP_BUNDLE->height, (cell)->tile_x, (cell)->tile_y, \
                                                           0),                                                      \
                        g_ScratchPadCellCursor)
  #define VIEWPORT_SOUTH_WALL_LIST(bank, cell)                                                                      \
      DecompWs_WallList((bank), (cell)->prim_slot, 11,                                                              \
                        ws_backdrop&& DecompWs_SteppedEdge(AREA_MAP_TILES, AREA_MAP_GRID, AREA_MAP_BUNDLE->width,   \
                                                           AREA_MAP_BUNDLE->height, (cell)->tile_x, (cell)->tile_y, \
                                                           1),                                                      \
                        g_ScratchPadCellCursor)
  #define VIEWPORT_RING_CELLS           ws_surface
  #define VIEWPORT_CELL_PACKETS         g_AreaWsCellPackets
  #define VIEWPORT_CELL_PACKET_COUNT    g_AreaWsCellPacketCount
  #define VIEWPORT_CELL_PACKET_CAPACITY VIEWPORT_CELL_CAPACITY
  #define VIEWPORT_PACKET_INDEX_TYPE    u16
  #define VIEWPORT_RESET_CELL_PACKETS() (g_AreaWsCellPacketCount = 0)

PORT_HELPER static inline u16 DecompWs_EmitCellPacket(u32* packets, u16* count, u16 capacity, u32 value) {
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
  #define VIEWPORT_DRAW_EXTENDED_CELLS(limit)     Area_CellDrawExtendedRing((limit))
  #define VIEWPORT_PREPARE_EXTENDED_RECORDS()     Area_PrepareExtendedRecords()
  #define VIEWPORT_DRAW_EXTENDED_RECORDS_SLICE(s) Area_DrawExtendedRecordsSlice((s))
  #define VIEWPORT_DRAW_EXTENDED_RECORDS()        Area_DrawExtendedRecords()
  #define VIEWPORT_INVALIDATE_CELL_CACHE()        Viewport_InvalidateCellCache()
  #define VIEWPORT_CELL_STORAGE_DEFINE()          typedef int DecompWs_CellStorageGuard_t

PORT_HELPER static inline void DecompWs_InsertionSortPackets(u32* packets, s32 count) {
    s32 i;

    for (i = 1; i < count; i++) {
        u32 key    = packets[i];
        u32 key_hi = key >> 16;
        s32 j      = i - 1;

        while (j >= 0 && (packets[j] >> 16) > key_hi) {
            packets[j + 1] = packets[j];
            j--;
        }
        packets[j + 1] = key;
    }
}

  #define VIEWPORT_SORT_CELL_PACKETS()                                                           \
      do {                                                                                       \
          DecompWs_InsertionSortPackets(VIEWPORT_CELL_PACKETS, (s32)VIEWPORT_CELL_PACKET_COUNT); \
          return;                                                                                \
      } while (0)

  #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                                     \
      do {                                                                                                            \
          AreaCell* ws_cell__ = (cell);                                                                               \
          POLY_FT4* ws_prim__ = (prim);                                                                               \
          ws_cell__->prim_slot |= Area_CellUpload(ws_cell__->tile_x, ws_cell__->tile_y, ws_prim__, g_GfxBufferIndex); \
          Area_CellUpload(ws_cell__->tile_x, ws_cell__->tile_y, ws_prim__, g_GfxBufferIndex ^ 1);                     \
          ws_prim__[0].pad1 = 0;                                                                                      \
      } while (0)

/* Exact mathematical floor division by 2 for signed tile-ring offsets. */
PORT_HELPER static inline s32 DecompWs_FloorDiv2(s32 n) {
    return (n < 0) ? ((n - 1) / 2) : (n / 2);
}

PORT_HELPER static inline s32 DecompWs_ExtTileX(s32 origin_x, s32 px, s32 py) {
    return origin_x + DecompWs_FloorDiv2(px + 1) + py;
}

PORT_HELPER static inline s32 DecompWs_ExtTileY(s32 origin_y, s32 px, s32 py) {
    return origin_y + DecompWs_FloorDiv2(px) - py;
}

PORT_HELPER static inline s32 DecompWs_ExtPadCols(s32 margin, int rotated) {
    s32 pad = margin > 0 ? ((margin + 15) / 16) + 4 : 0;
    return ClampS32(pad, rotated ? VIEWPORT_EXT_ROT_MIN_COLS : 0, VIEWPORT_EXT_MAX_PAD_COLS);
}

PORT_HELPER static inline s32 DecompWs_ExtPadRows(s32 margin, int rotated) {
    s32 pad = margin > 0 ? ((margin + 11) / 12) + 6 : 0;
    return ClampS32(pad, rotated ? VIEWPORT_EXT_ROT_MIN_ROWS : 0, VIEWPORT_EXT_MAX_PAD_ROWS);
}

PORT_HELPER static inline int DecompWs_InMainRingCell(s32 raw_row, s32 col, s32 grid_row, s32 col_offset) {
    if (raw_row < 0 || raw_row >= VIEWPORT_CELL_LAST_SLICE) {
        return 0;
    }
    if (col_offset <= 0) {
        return col >= 0 && col <= VIEWPORT_CELL_MAX_COL;
    }
    {
        s32 parity = ((grid_row + raw_row + 1) ^ 1) & 1;
        return col >= (col_offset + parity) && col < (VIEWPORT_CELL_MAX_COL + 1 - col_offset + parity);
    }
}

PORT_HELPER static inline int DecompWs_InExtBandInset(s32 raw_row, s32 col, s32 pad_r, s32 pad_c, s32 inset) {
    inset = MaxS32(inset, 0);
    if (raw_row >= 0 && raw_row < VIEWPORT_CELL_LAST_SLICE && col >= inset && col < VIEWPORT_CELL_MAX_COL + 1 - inset) {
        return 0;
    }
    return raw_row >= -pad_r && raw_row <= VIEWPORT_CELL_LAST_SLICE + pad_r && col >= -pad_c &&
           col <= VIEWPORT_CELL_MAX_COL + pad_c;
}

PORT_HELPER static inline int DecompWs_InExtBand(s32 raw_row, s32 col, s32 pad_r, s32 pad_c) {
    return DecompWs_InExtBandInset(raw_row, col, pad_r, pad_c, 0);
}

#endif /* native widescreen */

#endif /* HOOKS_VIEWPORT_CELLS_H */
