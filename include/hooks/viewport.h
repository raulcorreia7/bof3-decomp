#ifndef HOOKS_VIEWPORT_H
#define HOOKS_VIEWPORT_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

#if MATCHING && (DECOMP_FEATURE_WIDESCREEN || defined(HOOK_VIEWPORT_LEFT) || defined(HOOK_VIEWPORT_RIGHT) || \
                 defined(HOOK_VIEWPORT_PANORAMA) || defined(VIEWPORT_RING_INSET))
  #error "Host viewport hooks are invalid in a matching build"
#endif

/* Viewport in retail game coordinates, with exclusive right/bottom edges.
 * Enhanced hosts may extend the horizontal bounds. Retail and feature-disabled
 * builds use the original expressions. Vertical bounds are fixed. */
#if TARGET_PSX || !DECOMP_FEATURE_WIDESCREEN

  #undef HOOK_VIEWPORT_LEFT
  #undef HOOK_VIEWPORT_RIGHT
  #undef HOOK_VIEWPORT_PANORAMA
  #define HOOK_VIEWPORT_LEFT()                            (0)
  #define HOOK_VIEWPORT_RIGHT()                           (SCREEN_WIDTH)
  #define HOOK_VIEWPORT_WIDTH()                           (SCREEN_WIDTH)
  #define VIEWPORT_RING_INSET(inset)                      (inset)
  #define VIEWPORT_EXPAND_RING(inset)                     ((void)0)
  #define VIEWPORT_DRAW_RECORD(data, x, y, index, offset) g_AreaCellDrawHandlers[(data)[3]]((data), (x), (y))
  #define VIEWPORT_PLUME_JITTER(data, x, y, layer)        RANDOM_MASK(3)
  #define VIEWPORT_CELL_CULL_X(sx)                        ((u16)((sx) + 0x32) >= 0x1A5U)
  #define VIEWPORT_CELL_CULL_Y(sy)                        ((u16)((sy) + 0xC8) >= 0x1EBU)
  #define VIEWPORT_PART_VISIBLE_X(sx, pad, limit)         ((u16)((sx) + (pad)) < (limit))
  #define VIEWPORT_PART_VISIBLE_Y(sy, pad_t, limit)       ((u16)((sy) + (pad_t)) < (limit))
  #define VIEWPORT_SPRITE_PAIR_VISIBLE_Y(y_bot, y_top)    (((y_bot) >= -0x14) && ((y_top) < 0x105))
  #define VIEWPORT_SCENE_CULL_X(sx)                       (((u32)((sx) + 0x3C) & HALF_MASK) >= 0x1B9)
  #define VIEWPORT_SCENE_CULL_Y(sy)                       (((u32)((sy) + 0x96) & HALF_MASK) >= 0x1C3)
  #define VIEWPORT_CELL_PACKETS                           g_AreaCellPackets
  #define VIEWPORT_CELL_PACKET_COUNT                      g_AreaCellPacketCount
  #define VIEWPORT_CELL_PACKET_CAPACITY                   256U
  #define VIEWPORT_PACKET_INDEX_TYPE                      u8
  #define VIEWPORT_RESET_CELL_PACKETS()                   (g_AreaCellPacketCount = 0)
  #define VIEWPORT_EMIT_CELL_PACKET(idx, value) \
      do {                                      \
          (idx) = g_AreaCellPacketCount;        \
          g_AreaCellPacketCount += 1;           \
          g_AreaCellPackets[idx] = (value);     \
      } while (0)
  #define VIEWPORT_DRAW_EXTENDED_CELLS()   ((void)0)
  #define VIEWPORT_DRAW_EXTENDED_RECORDS() ((void)0)
  #define VIEWPORT_CELL_STORAGE_DEFINE()   typedef int DecompWs_CellStorageGuard_t
  #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                         \
      do {                                                                                                \
          (cell)->prim_slot |= Area_CellUpload((cell)->tile_x, (cell)->tile_y, (prim), g_GfxBufferIndex); \
          (value) = 1;                                                                                    \
          if (g_GfxBufferIndex == 0) {                                                                    \
              (value) = 2;                                                                                \
          }                                                                                               \
          (prim)[0].pad1 = (value);                                                                       \
      } while (0)
  #define VIEWPORT_SPRITE_CULL(actor, sx, sy)                             \
      do {                                                                \
          if ((u16)((sx) + 0x40) > 0x1C0 || (u16)((sy) + 0x40) > 0x170) { \
              (actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;              \
              return;                                                     \
          }                                                               \
          (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                 \
      } while (0)
  #define VIEWPORT_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)                                           \
      if ((((pad_r) + SCREEN_WIDTH) < (x)) || ((x) < -(s32)(pad_l)) || (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || \
          ((s16)(sy) < -(s32)(pad_t))) {                                                                          \
          SELF(Actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                      \
          return;                                                                                                 \
      }                                                                                                           \
      (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN
  #define VIEWPORT_EXPAND_TILE(tile)                 ((void)0)
  #define VIEWPORT_CLOUD_START()                     (0)
  #define VIEWPORT_CLOUD_END(end)                    (end)
  #define VIEWPORT_SCROLLED_PAST(retail, right)      (retail)
  #define HOOK_VIEWPORT_PANORAMA()                   ((void)0)
  #define VIEWPORT_LEFT_IF(cond, val)                (val)
  #define VIEWPORT_RIGHT_IF(cond, val)               (val)
  #define VIEWPORT_VIGNETTE_INIT_OUTER_X()           (400)
  #define VIEWPORT_VIGNETTE_OUTER_RX()               (240)
  #define VIEWPORT_VIGNETTE_FILL_MARGINS(layer)      ((void)0)
  #define VIEWPORT_RING_MAX_RADIUS(r)                (r)
  #define VIEWPORT_ARENA_RADIUS(r)                   (r)
  #define VIEWPORT_IRIS_OUTER_RADIUS(r)              (r)
  #define VIEWPORT_ENDING_SNAPSHOT_MARGINS(semi, c)  ((void)0)
  #define VIEWPORT_CELL_ROW_IN_RANGE(count)          ((u32)(count) < AREA_CELL_GRID_ROWS)
  #define VIEWPORT_ACTOR_SORT_ROW_KEY(actor, offset) (((actor)->sort_key + (offset)) << 8)
  #define VIEWPORT_GRID_ACTOR_SORT_OR_CULL(task, sort)      \
      do {                                                  \
          if ((u16)(task)->sort_key >= 0x37) {              \
              (task)->header.flags |= ACTOR_FLAG_OFFSCREEN; \
              return;                                       \
          }                                                 \
          (sort) = (u16)(task)->sort_key << 8;              \
      } while (0)
  #define VIEWPORT_WORLDMAP_CLOUD_RANGE(range)                     (range)
  #define VIEWPORT_WORLDMAP_CLOUD_SUBMIT(depth, flag, layer, size) GFX_AddPrim((layer), (size))
  #define VIEWPORT_DISPATCH_UI_PANEL(fn)                           (fn)()
  #define VIEWPORT_PANEL_OFF_RIGHT()                               (SCREEN_WIDTH)
  #define VIEWPORT_PANEL_OFF_LEFT(x)                               (x)
  #define VIEWPORT_PANEL_STEP_X(step)                              (step)
  #define VIEWPORT_TEEPO_SHADE_START()                             (0)
  #define VIEWPORT_TEEPO_SHADE_STEP(step)                          (step)
  #define VIEWPORT_TEEPO_SHADE_END(end)                            (end)
  #define VIEWPORT_CORNER_LEFT_X(x)                                (x)
  #define VIEWPORT_CORNER_RIGHT_X(x)                               (x)
  #define VIEWPORT_PROPORTIONAL_X(x)                               (x)
  #define VIEWPORT_PILLAR_OFFSCREEN_X(sx)                          ((u16)((sx) + 0x14) >= 0x169)
  #define VIEWPORT_SE_TRANSITION_PAN(sx, pan)                 \
      do {                                                    \
          (pan) = ((sx) + SE_TRANSITION_X_MARGIN) / 4;        \
          if ((sx) < -SE_TRANSITION_X_MARGIN) {               \
              (pan) = 0;                                      \
          }                                                   \
          if ((sx) > SCREEN_WIDTH + SE_TRANSITION_X_MARGIN) { \
              (pan) = PERCENT_FULL;                           \
          }                                                   \
      } while (0)
  #define VIEWPORT_SE_PAN_DISTANCE(dist) (dist)

#else /* native widescreen */

  #ifndef HOOK_VIEWPORT_LEFT
    #define HOOK_VIEWPORT_LEFT() (0)
  #endif
  #ifndef HOOK_VIEWPORT_RIGHT
    #define HOOK_VIEWPORT_RIGHT() (SCREEN_WIDTH)
  #endif
  #define HOOK_VIEWPORT_WIDTH() ((s32)HOOK_VIEWPORT_RIGHT() - (s32)HOOK_VIEWPORT_LEFT())

/* Screen dimensions and host hooks may only be declared after this header. */
SEAM_HELPER static inline s32 DecompWs_MaxMargin(s32 left, s32 right, s32 width) {
    return -left > right - width ? -left : right - width;
}

  #define VIEWPORT_MAX_MARGIN() DecompWs_MaxMargin(HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)

  #ifndef VIEWPORT_RING_INSET
/* Expand the ring symmetrically so rotated wide and ultrawide cameras cover
 * visible corner cells. */
SEAM_HELPER static inline s32 DecompWs_RingInset(s32 inset, s32 margin) {
    s32 cells;
    if (margin <= 0) {
        return inset;
    }
    cells = (margin + 127) / 20;
    return inset > cells ? inset - cells : 0;
}

    #define VIEWPORT_RING_INSET(inset) DecompWs_RingInset((inset), VIEWPORT_MAX_MARGIN())
  #endif

/* The world map skips two fewer record columns on either side of the terrain ring. */
SEAM_HELPER static inline int DecompWs_MarginRecord(s32 index, s32 offset, s32 retail, int world, s32 columns) {
    s32 column = index + offset;
    if (world) {
        retail = retail < 2 ? 0 : retail - 2;
    }
    return column < retail || column >= columns - retail;
}

  #define VIEWPORT_EXPAND_RING(inset) ((inset) = VIEWPORT_RING_INSET(inset))

    /* Plumes use no record payload. Pass a null payload only to that handler in the extra columns,
 * so drawing them never consumes the eight rolls used by a retail plume. */
  #define VIEWPORT_DRAW_RECORD(data, x, y, index, offset)                                                      \
      do {                                                                                                     \
          CellDrawCallback draw_ = g_AreaCellDrawHandlers[(data)[3]];                                          \
          int              margin_ =                                                                           \
              draw_ == Area_DrawCellPlume &&                                                                   \
              DecompWs_MarginRecord((index), (offset), g_AreaRingInset,                                        \
                                    g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP, AREA_CELL_GRID_COLS); \
          draw_(margin_ ? NULL : (data), (x), (y));                                                            \
      } while (0)

  #define VIEWPORT_PLUME_JITTER(data, x, y, layer)                                                              \
      ((data) ? RANDOM_MASK(3) : (s32)((g_FrameCount / 2 + (layer) * 3 + (u32)(x) / 128 + (u32)(y) / 128) & 3))

  #define VIEWPORT_EXT_CELL_CAPACITY    4096

extern u32  g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];
extern u16  g_AreaWsCellPacketCount;
extern void Area_CellDrawExtendedRing(void);
extern void Area_DrawExtendedRecords(void);

  #define VIEWPORT_CELL_PACKETS         g_AreaWsCellPackets
  #define VIEWPORT_CELL_PACKET_COUNT    g_AreaWsCellPacketCount
  #define VIEWPORT_CELL_PACKET_CAPACITY VIEWPORT_CELL_CAPACITY
  #define VIEWPORT_PACKET_INDEX_TYPE    u16
  #define VIEWPORT_RESET_CELL_PACKETS() (g_AreaWsCellPacketCount = 0)
  #define VIEWPORT_EMIT_CELL_PACKET(idx, value)        \
      do {                                             \
          (idx) = g_AreaWsCellPacketCount;             \
          if ((idx) < VIEWPORT_CELL_PACKET_CAPACITY) { \
              g_AreaWsCellPacketCount += 1;            \
              g_AreaWsCellPackets[idx] = (value);      \
          }                                            \
      } while (0)
  #define VIEWPORT_DRAW_EXTENDED_CELLS()   Area_CellDrawExtendedRing()
  #define VIEWPORT_DRAW_EXTENDED_RECORDS() Area_DrawExtendedRecords()

  #define VIEWPORT_LINK_PACKET_(row, list, pkt)                                                                    \
      (setaddr(g_AreaCellPacketLists[row][list].tail, pkt), g_AreaCellPacketLists[row][list].tail = (P_TAG*)(pkt))

  #if !MATCHING
    #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                         \
        do {                                                                                                \
            (cell)->prim_slot |= Area_CellUpload((cell)->tile_x, (cell)->tile_y, (prim), g_GfxBufferIndex); \
            Area_CellUpload((cell)->tile_x, (cell)->tile_y, (prim), g_GfxBufferIndex ^ 1);                  \
            (prim)[0].pad1 = 0;                                                                             \
        } while (0)
  #else
    #define VIEWPORT_CELL_UPLOAD(cell, prim, value)                                                         \
        do {                                                                                                \
            (cell)->prim_slot |= Area_CellUpload((cell)->tile_x, (cell)->tile_y, (prim), g_GfxBufferIndex); \
            (value) = 1;                                                                                    \
            if (g_GfxBufferIndex == 0) {                                                                    \
                (value) = 2;                                                                                \
            }                                                                                               \
            (prim)[0].pad1 = (value);                                                                       \
        } while (0)
  #endif

  /* Defines native-only cell packet storage, extended outer-ring primitive pool,
   * and extended outer-band terrain/record draw helpers. Invoke once in area_cell.c. */
  #define VIEWPORT_CELL_STORAGE_DEFINE()                                                                       \
      u32             g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];                                             \
      u16             g_AreaWsCellPacketCount;                                                                 \
      static POLY_FT4 s_AreaWsExtPrims[VIEWPORT_EXT_CELL_CAPACITY][GFX_BUFFER_COUNT];                          \
                                                                                                               \
      SEAM_HELPER void Area_CellDrawExtendedRing(void) {                                                       \
          s32            margin;                                                                               \
          int            rotated;                                                                              \
          s32            pad_c;                                                                                \
          s32            pad_r;                                                                                \
          s32            origin_x;                                                                             \
          s32            origin_y;                                                                             \
          s32            bank;                                                                                 \
          s32            width;                                                                                \
          s32            height;                                                                               \
          s32            ext_count;                                                                            \
          s32            px;                                                                                   \
          s32            py;                                                                                   \
          AreaMapBundle* bundle;                                                                               \
          s16*           screen_xy;                                                                            \
                                                                                                               \
          margin  = VIEWPORT_MAX_MARGIN();                                                                     \
          rotated = (g_AreaCameraAngle.vz != ANGLE_45) || (g_AreaCameraAngle.vx != -682);                      \
          if (margin <= 0 && !rotated) {                                                                       \
              return;                                                                                          \
          }                                                                                                    \
          bundle = AREA_MAP_BUNDLE;                                                                            \
          if (bundle == NULL || bundle->width <= 2 || bundle->height <= 2 ||                                   \
              g_GameArea.area_id == AREA_ID_DESERT_OF_DEATH_MAP) {                                             \
              return;                                                                                          \
          }                                                                                                    \
          width     = bundle->width;                                                                           \
          height    = bundle->height;                                                                          \
          pad_c     = DecompWs_ExtPadCols(margin, rotated);                                                    \
          pad_r     = DecompWs_ExtPadRows(margin, rotated);                                                    \
          origin_x  = g_AreaMap.tile_origin_x;                                                                 \
          origin_y  = g_AreaMap.tile_origin_y;                                                                 \
          bank      = g_GfxBufferIndex;                                                                        \
          screen_xy = g_ScratchPad.screen;                                                                     \
          ext_count = 0;                                                                                       \
                                                                                                               \
          for (px = -pad_r; px <= 55 + pad_r; px++) {                                                          \
              s32 clamped_row = (px < 0) ? 0 : ((px >= AREA_CELL_GRID_ROWS) ? (AREA_CELL_GRID_ROWS - 1) : px); \
              for (py = -pad_c; py < AREA_CELL_GRID_COLS + pad_c; py++) {                                      \
                  s32       tile_x;                                                                            \
                  s32       tile_y;                                                                            \
                  u16       tile;                                                                              \
                  s8*       heights;                                                                           \
                  s8*       next_row_heights;                                                                  \
                  u32*      entry;                                                                             \
                  u32       tile_word;                                                                         \
                  u32       east_word;                                                                         \
                  u32       south_word;                                                                        \
                  s32       flags;                                                                             \
                  s32       has_east;                                                                          \
                  s32       has_south;                                                                         \
                  s32       corner_x;                                                                          \
                  s32       corner_y;                                                                          \
                  s32       sz;                                                                                \
                  POLY_FT4* top_prim;                                                                          \
                  POLY_FT4* wall_prim;                                                                         \
                                                                                                               \
                  if (px >= 0 && px < 0x37 && py >= 0 && py < AREA_CELL_GRID_COLS) {                           \
                      continue;                                                                                \
                  }                                                                                            \
                  tile_x = DecompWs_ExtTileX(origin_x, px, py);                                                \
                  tile_y = DecompWs_ExtTileY(origin_y, px, py);                                                \
                  if (tile_x <= 0 || tile_x >= width - 1 || tile_y <= 0 || tile_y >= height - 1) {             \
                      continue;                                                                                \
                  }                                                                                            \
                  tile = AREA_MAP_GRID[tile_x + tile_y * width];                                               \
                  if (tile == 0) {                                                                             \
                      continue;                                                                                \
                  }                                                                                            \
                  if (ext_count + 3 > VIEWPORT_EXT_CELL_CAPACITY) {                                            \
                      return;                                                                                  \
                  }                                                                                            \
                  heights                   = (s8*)AREA_MAP_CELLS + tile_y * width * 4 + tile_x * 4;           \
                  g_ScratchPadVectors[0].vx = (tile_x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);             \
                  g_ScratchPadVectors[0].vy = (tile_y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);             \
                  g_ScratchPadVectors[0].vz = -(heights[0] * 0x10);                                            \
                  gte_ldv0(&g_ScratchPadVectors[0]);                                                           \
                  gte_rtps();                                                                                  \
                  gte_stsz(&sz);                                                                               \
                  gte_stsxy(screen_xy);                                                                        \
                  if (sz <= 16 || VIEWPORT_CELL_CULL_X(screen_xy[0]) || VIEWPORT_CELL_CULL_Y(screen_xy[1])) {  \
                      continue;                                                                                \
                  }                                                                                            \
                                                                                                               \
                  top_prim = &s_AreaWsExtPrims[ext_count++][bank];                                             \
                  SetPolyFT4(top_prim);                                                                        \
                  SetShadeTex(top_prim, 0);                                                                    \
                  entry     = &AREA_MAP_TILES[tile];                                                           \
                  tile_word = *entry++;                                                                        \
                  flags     = ((tile_word & 0x40000000) >> 15) | (tile_word & 0x4000);                         \
                  Area_ApplyTileToQuad(tile_word, top_prim, 1);                                                \
                                                                                                               \
                  next_row_heights = heights + width * 4;                                                      \
                  south_word       = 0;                                                                        \
                  has_south        = (next_row_heights[0] < heights[2]) | (next_row_heights[1] < heights[3]);  \
                  if (has_south) {                                                                             \
                      south_word = *entry++;                                                                   \
                      flags |= (south_word & 0x40000000) >> 18;                                                \
                  }                                                                                            \
                  east_word = 0;                                                                               \
                  has_east  = (heights[4] < heights[1]) | (heights[6] < heights[3]);                           \
                  if (has_east) {                                                                              \
                      east_word = *entry;                                                                      \
                      if (east_word != 0) {                                                                    \
                          flags |= (east_word & 0x40000000) >> 17;                                             \
                      } else {                                                                                 \
                          has_east = 0;                                                                        \
                      }                                                                                        \
                  }                                                                                            \
                                                                                                               \
                  LOWU(top_prim->x0) = LOWU(*screen_xy);                                                       \
                  corner_x           = g_ScratchPadVectors[0].vx;                                              \
                  corner_y           = g_ScratchPadVectors[0].vy;                                              \
                  setVector(&g_ScratchPadVectors[1], corner_x + 0x80, corner_y, -(heights[1] * 0x10));         \
                  setVector(&g_ScratchPadVectors[2], corner_x, corner_y + 0x80, -(heights[2] * 0x10));         \
                  setVector(&g_ScratchPadVectors[3], corner_x + 0x80, corner_y + 0x80, -(heights[3] * 0x10));  \
                  gte_ldv3c(&g_ScratchPadVectors[1]);                                                          \
                  gte_rtpt();                                                                                  \
                  gte_stsz(&sz);                                                                               \
                  if (sz <= 16) {                                                                              \
                      ext_count--;                                                                             \
                      continue;                                                                                \
                  }                                                                                            \
                  gte_stsxy3((s32*)&top_prim->x1, (s32*)&top_prim->x2, (s32*)&top_prim->x3);                   \
                                                                                                               \
                  if (flags & 0x8000) {                                                                        \
                      if (flags & 0x4000) {                                                                    \
                          VIEWPORT_LINK_PACKET_((clamped_row != 0) ? clamped_row - 1 : 0, bank, top_prim);     \
                      } else {                                                                                 \
                          VIEWPORT_LINK_PACKET_(clamped_row, bank + 2, top_prim);                              \
                      }                                                                                        \
                  } else {                                                                                     \
                      VIEWPORT_LINK_PACKET_(clamped_row, bank, top_prim);                                      \
                  }                                                                                            \
                                                                                                               \
                  if (has_east) {                                                                              \
                      s32 east_x = (tile_x << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);                        \
                      s32 wall_y = (tile_y - 0x80) << 7;                                                       \
                      s8* eh     = heights + 4;                                                                \
                      wall_prim  = &s_AreaWsExtPrims[ext_count++][bank];                                       \
                      SetPolyFT4(wall_prim);                                                                   \
                      SetShadeTex(wall_prim, 0);                                                               \
                      Area_ApplyTileToQuad(east_word, wall_prim, 1);                                           \
                      LOWU(wall_prim->x0)       = LOWU(top_prim->x3);                                          \
                      LOWU(wall_prim->x1)       = LOWU(top_prim->x1);                                          \
                      g_ScratchPadVectors[0].vx = east_x;                                                      \
                      g_ScratchPadVectors[0].vy = wall_y - AREA_CELL_HALF;                                     \
                      g_ScratchPadVectors[0].vz = -(eh[0] * 0x10);                                             \
                      setVector(&g_ScratchPadVectors[1], east_x, wall_y + AREA_CELL_HALF, -(eh[2] * 0x10));    \
                      gte_ldv3c(&g_ScratchPadVectors[0]);                                                      \
                      VIEWPORT_LINK_PACKET_(clamped_row, bank + (((flags >> 0xC) & 2) ^ 2), wall_prim);        \
                      gte_rtpt();                                                                              \
                      gte_stsxy3((s32*)&wall_prim->x3, (s32*)&wall_prim->x2, (s32*)screen_xy);                 \
                  }                                                                                            \
                                                                                                               \
                  if (has_south) {                                                                             \
                      s32 south_y = (tile_y << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);                       \
                      s32 wall_x  = (tile_x - 0x80) << 7;                                                      \
                      s8* sh      = next_row_heights;                                                          \
                      wall_prim   = &s_AreaWsExtPrims[ext_count++][bank];                                      \
                      SetPolyFT4(wall_prim);                                                                   \
                      SetShadeTex(wall_prim, 0);                                                               \
                      Area_ApplyTileToQuad(south_word, wall_prim, 1);                                          \
                      LOWU(wall_prim->x0)       = LOWU(top_prim->x2);                                          \
                      LOWU(wall_prim->x1)       = LOWU(top_prim->x3);                                          \
                      g_ScratchPadVectors[0].vx = wall_x - AREA_CELL_HALF;                                     \
                      g_ScratchPadVectors[0].vy = south_y;                                                     \
                      g_ScratchPadVectors[0].vz = -(sh[0] * 0x10);                                             \
                      setVector(&g_ScratchPadVectors[1], wall_x + AREA_CELL_HALF, south_y, -(sh[1] * 0x10));   \
                      gte_ldv3c(&g_ScratchPadVectors[0]);                                                      \
                      VIEWPORT_LINK_PACKET_(clamped_row, bank + (((flags >> 0xB) & 2) ^ 2), wall_prim);        \
                      gte_rtpt();                                                                              \
                      gte_stsxy3((s32*)&wall_prim->x2, (s32*)&wall_prim->x3, (s32*)screen_xy);                 \
                  }                                                                                            \
              }                                                                                                \
          }                                                                                                    \
      }                                                                                                        \
                                                                                                               \
      SEAM_HELPER void Area_DrawExtendedRecords(void) {                                                        \
          s32            margin;                                                                               \
          int            rotated;                                                                              \
          s32            pad_c;                                                                                \
          s32            pad_r;                                                                                \
          s32            origin_x;                                                                             \
          s32            origin_y;                                                                             \
          AreaMapBundle* bundle;                                                                               \
          u8*            record;                                                                               \
                                                                                                               \
          margin  = VIEWPORT_MAX_MARGIN();                                                                     \
          rotated = (g_AreaCameraAngle.vz != ANGLE_45) || (g_AreaCameraAngle.vx != -682);                      \
          if (margin <= 0 && !rotated) {                                                                       \
              return;                                                                                          \
          }                                                                                                    \
          bundle = AREA_MAP_BUNDLE;                                                                            \
          if (bundle == NULL || bundle->width <= 2 || bundle->height <= 2 ||                                   \
              g_GameArea.area_id == AREA_ID_DESERT_OF_DEATH_MAP) {                                             \
              return;                                                                                          \
          }                                                                                                    \
          pad_c    = DecompWs_ExtPadCols(margin, rotated);                                                     \
          pad_r    = DecompWs_ExtPadRows(margin, rotated);                                                     \
          origin_x = g_AreaMap.tile_origin_x;                                                                  \
          origin_y = g_AreaMap.tile_origin_y;                                                                  \
          record   = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4;                                  \
          while (*(u32*)record != 0) {                                                                         \
              s32 cell_words = ((AreaMapCellHeader*)record)->words_02;                                         \
              s32 cell_x     = ((AreaMapCellHeader*)record)->x_01;                                             \
              s32 cell_y     = ((AreaMapCellHeader*)record)->y_00;                                             \
              s32 dx         = cell_x - origin_x;                                                              \
              s32 dy         = cell_y - origin_y;                                                              \
              s32 raw_row    = dx + dy;                                                                        \
              s32 col        = DecompWs_FloorDiv2(dx - dy);                                                    \
              u8* end        = record + cell_words * 4;                                                        \
                                                                                                               \
              if (cell_words <= 0) {                                                                           \
                  break;                                                                                       \
              }                                                                                                \
              if (DecompWs_InExtBand(raw_row, col, pad_r, pad_c)) {                                            \
                  u8* cmd = record + 4;                                                                        \
                  while (cmd < end) {                                                                          \
                      CellDrawCallback draw;                                                                   \
                                                                                                               \
                      if (cmd[2] == 0) {                                                                       \
                          break;                                                                               \
                      }                                                                                        \
                      if (cmd[3] < AREA_CELL_DRAW_HANDLER_COUNT) {                                             \
                          draw = g_AreaCellDrawHandlers[cmd[3]];                                               \
                          HOOK_BEGIN_FIELD_MODEL(cmd);                                                         \
                          draw((draw == Area_DrawCellPlume) ? NULL : cmd, cell_x, cell_y);                     \
                          HOOK_END_FIELD_DRAW();                                                               \
                      }                                                                                        \
                      cmd += cmd[2] * 4;                                                                       \
                  }                                                                                            \
              }                                                                                                \
              record = end;                                                                                    \
          }                                                                                                    \
      }                                                                                                        \
      typedef int DecompWs_CellStorageGuard_t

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
    s32 pad = margin > 0 ? ((margin + 19) / 20) + 2 : 0;
    if (rotated && pad < 14) {
        pad = 14;
    }
    return pad > 14 ? 14 : pad;
}

SEAM_HELPER static inline s32 DecompWs_ExtPadRows(s32 margin, int rotated) {
    s32 pad = margin > 0 ? ((margin + 15) / 16) + 2 : 0;
    if (rotated && pad < 24) {
        pad = 24;
    }
    return pad > 24 ? 24 : pad;
}

SEAM_HELPER static inline int DecompWs_InExtBand(s32 raw_row, s32 col, s32 pad_r, s32 pad_c) {
    if (raw_row >= 0 && raw_row <= 55 && col >= 0 && col <= 27) {
        return 0;
    }
    return raw_row >= -pad_r && raw_row <= 55 + pad_r && col >= -pad_c && col <= 27 + pad_c;
}

SEAM_HELPER static inline int DecompWs_OutsideX(s32 x, s32 pad_l, s32 pad_r, s32 left, s32 right) {
    return x < left - pad_l || x > right + pad_r;
}

/* Allow a projected far corner to cross the edge before its cell anchor, scaling
 * horizontal padding for wide and ultrawide cameras. Keep the original inclusive
 * 50-pixel padding at native width. */
SEAM_HELPER static inline int DecompWs_OutsideCell(s32 x, s32 left, s32 right, s32 width) {
    s32 pad = (left < 0 || right > width) ? (160 + DecompWs_MaxMargin(left, right, width) / 4) : 50;
    return DecompWs_OutsideX(x, pad, pad, left, right);
}

/* Widen vertical cell culling on native widescreen so rotated/elevated cells
 * entering from above or below are kept. */
SEAM_HELPER static inline int DecompWs_OutsideCellY(s32 y, s32 height) {
    return y < -320 || y > height + 240;
}

  #define VIEWPORT_CELL_CULL_X(sx) DecompWs_OutsideCell((sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)
  #define VIEWPORT_CELL_CULL_Y(sy) DecompWs_OutsideCellY((s16)(sy), SCREEN_HEIGHT)

/* Widen horizontal part anchor visibility on native widescreen and ultrawide
 * cameras while preserving larger retail pads. */
SEAM_HELPER static inline int DecompWs_PartVisibleX(s32 x, s32 pad, s32 left, s32 right, s32 width) {
    s32 pad_eff;
    if (left < 0 || right > width) {
        s32 base = pad > 0xA0 ? pad : 0xA0;
        pad_eff  = base + DecompWs_MaxMargin(left, right, width) / 4;
    } else {
        pad_eff = pad > 0x60 ? pad : 0x60;
    }
    return !DecompWs_OutsideX(x, pad_eff, pad_eff, left, right);
}

SEAM_HELPER static inline int DecompWs_PartVisibleY(s32 y, s32 height) {
    return y >= -256 && y <= height + 200;
}

  #define VIEWPORT_PART_VISIBLE_X(sx, pad, limit)                                                        \
      DecompWs_PartVisibleX((s16)(sx), (pad), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)
  #define VIEWPORT_PART_VISIBLE_Y(sy, pad_t, limit)    DecompWs_PartVisibleY((s16)(sy), SCREEN_HEIGHT)
  #define VIEWPORT_SPRITE_PAIR_VISIBLE_Y(y_bot, y_top) (((s16)(y_bot) >= -256) && ((s16)(y_top) <= SCREEN_HEIGHT + 200))

/* Expand horizontal scene-part cull padding when widescreen is active, scaling
 * with ultrawide margin. Keep the original 0x3C padding at native width. */
SEAM_HELPER static inline int DecompWs_OutsideScene(s32 x, s32 left, s32 right, s32 width) {
    s32 pad = (left < 0 || right > width) ? (0xA0 + DecompWs_MaxMargin(left, right, width) / 4) : 0x3C;
    return DecompWs_OutsideX(x, pad, pad, left, right);
}

SEAM_HELPER static inline int DecompWs_OutsideSceneY(s32 y, s32 height) {
    return y < -256 || y > height + 200;
}

  #define VIEWPORT_SCENE_CULL_X(sx)                                                               \
      DecompWs_OutsideScene((s16)(sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)
  #define VIEWPORT_SCENE_CULL_Y(sy) DecompWs_OutsideSceneY((s16)(sy), SCREEN_HEIGHT)

    /* Keep the gameplay flag tied to retail bounds, even for actors drawn in the margins. */
  #define VIEWPORT_CULL(actor, off_actor, sx, sy, pad_r, pad_l, pad_b, pad_t)                                    \
      do {                                                                                                       \
          s32 ws_x_      = (sx);                                                                                 \
          s32 ws_y_      = (s16)(sy);                                                                            \
          s32 ws_left_   = HOOK_VIEWPORT_LEFT();                                                                 \
          s32 ws_right_  = HOOK_VIEWPORT_RIGHT();                                                                \
          s32 ws_margin_ = DecompWs_MaxMargin(ws_left_, ws_right_, SCREEN_WIDTH);                                \
          s32 ws_wide_   = (ws_left_ < 0 || ws_right_ > SCREEN_WIDTH);                                           \
          s32 ws_ex_     = ws_wide_ ? (0x60 + ws_margin_ / 4) : 0;                                               \
          s32 ws_ey_     = ws_wide_ ? 0x40 : 0;                                                                  \
          int ws_out_y_  = ws_y_ < -(s32)(pad_t) || ws_y_ > SCREEN_HEIGHT + (pad_b);                             \
          int ws_draw_y_ = ws_y_ < -(s32)(pad_t) - ws_ey_ || ws_y_ > SCREEN_HEIGHT + (pad_b) + ws_ey_;           \
          if (ws_out_y_ || DecompWs_OutsideX(ws_x_, (pad_l), (pad_r), 0, SCREEN_WIDTH)) {                        \
              (off_actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                 \
          } else {                                                                                               \
              (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                    \
          }                                                                                                      \
          if (ws_draw_y_ || DecompWs_OutsideX(ws_x_, (pad_l) + ws_ex_, (pad_r) + ws_ex_, ws_left_, ws_right_)) { \
              return;                                                                                            \
          }                                                                                                      \
      } while (0)
  #define VIEWPORT_SPRITE_CULL(actor, sx, sy) VIEWPORT_CULL(actor, actor, (s16)(sx), sy, 0x40, 0x40, 0x40, 0x40)
  #define VIEWPORT_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)    \
      VIEWPORT_CULL(actor, SELF(Actor), x, sy, pad_r, pad_l, pad_b, pad_t)

  #define VIEWPORT_EXPAND_TILE(tile)                                                      \
      do {                                                                                \
          if ((tile)->x0 == 0 && (tile)->w >= SCREEN_WIDTH) {                             \
              s32 ws_left_ = HOOK_VIEWPORT_LEFT();                                        \
              (tile)->x0   = ws_left_;                                                    \
              (tile)->w    = (tile)->w + HOOK_VIEWPORT_RIGHT() - ws_left_ - SCREEN_WIDTH; \
          }                                                                               \
      } while (0)
  #define VIEWPORT_CLOUD_START()                (HOOK_VIEWPORT_LEFT() < -256 ? -2 : (HOOK_VIEWPORT_LEFT() < 0 ? -1 : 0))
  #define VIEWPORT_CLOUD_END(end)               (HOOK_VIEWPORT_RIGHT() > 512 ? ((end) + 1) : (end))
  #define VIEWPORT_SCROLLED_PAST(retail, right) ((retail) && (right) <= HOOK_VIEWPORT_LEFT())
  #ifndef HOOK_VIEWPORT_PANORAMA
    #define HOOK_VIEWPORT_PANORAMA() ((void)0)
  #endif
  #define VIEWPORT_LEFT_IF(cond, val)      ((cond) ? HOOK_VIEWPORT_LEFT() : (val))
  #define VIEWPORT_RIGHT_IF(cond, val)     ((cond) ? HOOK_VIEWPORT_RIGHT() : (val))

SEAM_HELPER static inline s32 DecompWs_ScaleWidth(s32 value, s32 margin, s32 width) {
    return margin > 0 ? (value * (width + margin * 2)) / width : value;
}

  #define VIEWPORT_VIGNETTE_OUTER_RX()     (240 + VIEWPORT_MAX_MARGIN() * 2)
  #define VIEWPORT_VIGNETTE_INIT_OUTER_X() (SCREEN_HALF_WIDTH + VIEWPORT_VIGNETTE_OUTER_RX())
  #define VIEWPORT_VIGNETTE_FILL_MARGINS(layer)                                   \
      do {                                                                        \
          s32 ws_left_   = HOOK_VIEWPORT_LEFT();                                  \
          s32 ws_right_  = HOOK_VIEWPORT_RIGHT();                                 \
          s32 ws_margin_ = DecompWs_MaxMargin(ws_left_, ws_right_, SCREEN_WIDTH); \
          if (ws_margin_ > 0) {                                                   \
              s32   ws_edge_l_ = SCREEN_HALF_WIDTH - (240 + ws_margin_);          \
              s32   ws_edge_r_ = SCREEN_HALF_WIDTH + (240 + ws_margin_);          \
              TILE* ws_tile_;                                                     \
              if (ws_left_ < ws_edge_l_) {                                        \
                  ws_tile_ = GFX_CURSOR(TILE);                                    \
                  SetTile(ws_tile_);                                              \
                  PSX_SET_SEMI_TRANSPARENT(ws_tile_);                             \
                  setXY0(ws_tile_, ws_left_, 0);                                  \
                  setWH(ws_tile_, ws_edge_l_ - ws_left_, SCREEN_HEIGHT);          \
                  setRGB0(ws_tile_, 255, 255, 255);                               \
                  GFX_AddPrim((layer), sizeof(TILE));                             \
              }                                                                   \
              if (ws_right_ > ws_edge_r_) {                                       \
                  ws_tile_ = GFX_CURSOR(TILE);                                    \
                  SetTile(ws_tile_);                                              \
                  PSX_SET_SEMI_TRANSPARENT(ws_tile_);                             \
                  setXY0(ws_tile_, ws_edge_r_, 0);                                \
                  setWH(ws_tile_, ws_right_ - ws_edge_r_, SCREEN_HEIGHT);         \
                  setRGB0(ws_tile_, 255, 255, 255);                               \
                  GFX_AddPrim((layer), sizeof(TILE));                             \
              }                                                                   \
          }                                                                       \
      } while (0)
  #define VIEWPORT_RING_MAX_RADIUS(r)   ((r) + VIEWPORT_MAX_MARGIN() * 2)
  #define VIEWPORT_ARENA_RADIUS(r)      DecompWs_ScaleWidth((r), VIEWPORT_MAX_MARGIN(), SCREEN_WIDTH)
  #define VIEWPORT_IRIS_OUTER_RADIUS(r) DecompWs_ScaleWidth((r), VIEWPORT_MAX_MARGIN(), SCREEN_WIDTH)
  #define VIEWPORT_ENDING_SNAPSHOT_MARGINS(semi, c)                         \
      do {                                                                  \
          if ((u8)(semi) == 0) {                                            \
              s32   ws_left_  = HOOK_VIEWPORT_LEFT();                       \
              s32   ws_right_ = HOOK_VIEWPORT_RIGHT();                      \
              TILE* ws_tile_;                                               \
              if (ws_left_ < 0) {                                           \
                  ws_tile_ = GFX_CURSOR(TILE);                              \
                  SetTile(ws_tile_);                                        \
                  SetSemiTrans(ws_tile_, 0);                                \
                  setXY0(ws_tile_, ws_left_, 0);                            \
                  setWH(ws_tile_, -ws_left_, SCREEN_HEIGHT);                \
                  setRGB0(ws_tile_, 0, 0, 0);                               \
                  GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));        \
              }                                                             \
              if (ws_right_ > SCREEN_WIDTH) {                               \
                  ws_tile_ = GFX_CURSOR(TILE);                              \
                  SetTile(ws_tile_);                                        \
                  SetSemiTrans(ws_tile_, 0);                                \
                  setXY0(ws_tile_, SCREEN_WIDTH, 0);                        \
                  setWH(ws_tile_, ws_right_ - SCREEN_WIDTH, SCREEN_HEIGHT); \
                  setRGB0(ws_tile_, 0, 0, 0);                               \
                  GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));        \
              }                                                             \
          }                                                                 \
      } while (0)

SEAM_HELPER static inline int DecompWs_ClampCellRow(s32* row, s32 limit, int wide_or_rot) {
    if ((u32)(*row) < (u32)limit) {
        return 1;
    }
    if (wide_or_rot && *row >= -24 && *row < limit + 24) {
        *row = (*row < 0) ? 0 : (limit - 1);
        return 1;
    }
    return 0;
}

  #define VIEWPORT_CELL_ROW_IN_RANGE(count)                                                      \
      DecompWs_ClampCellRow(&(count), AREA_CELL_GRID_ROWS,                                       \
                            (HOOK_VIEWPORT_LEFT() < 0 || HOOK_VIEWPORT_RIGHT() > SCREEN_WIDTH || \
                             g_AreaCameraAngle.vz != ANGLE_45 || g_AreaCameraAngle.vx != -682))

SEAM_HELPER static inline u16 DecompWs_ActorSortRowKey(s32 row) {
    if (row >= -24 && row <= 0x36 + 24) {
        if (row < 0) {
            row = 0;
        } else if (row > 0x36) {
            row = 0x36;
        }
    }
    return (u16)(row << 8);
}

  #define VIEWPORT_ACTOR_SORT_ROW_KEY(actor, offset)                        \
      DecompWs_ActorSortRowKey((s32)(s16)(actor)->sort_key + (s32)(offset))

  #define VIEWPORT_GRID_ACTOR_SORT_OR_CULL(task, sort)      \
      do {                                                  \
          s32 ws_row_ = (s16)(task)->sort_key;              \
          if ((u16)(task)->sort_key >= 0x37) {              \
              (task)->header.flags |= ACTOR_FLAG_OFFSCREEN; \
          }                                                 \
          if (ws_row_ < -24 || ws_row_ >= 0x37 + 24) {      \
              return;                                       \
          }                                                 \
          if (ws_row_ < 0) {                                \
              ws_row_ = 0;                                  \
          } else if (ws_row_ >= 0x37) {                     \
              ws_row_ = 0x36;                               \
          }                                                 \
          (sort) = (u16)ws_row_ << 8;                       \
      } while (0)

  #define VIEWPORT_WORLDMAP_CLOUD_RANGE(range) ((range) + (VIEWPORT_MAX_MARGIN() + 15) / 16)
  #define VIEWPORT_WORLDMAP_CLOUD_SUBMIT(depth, flag, layer, size)                \
      do {                                                                        \
          if ((depth) > 0 && (((u32)(flag) & ((1u << 31) | (1u << 17))) == 0u)) { \
              GFX_AddPrim((layer), (size));                                       \
          }                                                                       \
      } while (0)

  #define VIEWPORT_DISPATCH_UI_PANEL(fn)                                                                           \
      do {                                                                                                         \
          s32 ws_left_  = HOOK_VIEWPORT_LEFT();                                                                    \
          s32 ws_right_ = HOOK_VIEWPORT_RIGHT();                                                                   \
          s16 ws_saved_ = g_UIPanelCurrent->pos.vx;                                                                \
          int ws_shift_ = (ws_left_ < 0 || ws_right_ > SCREEN_WIDTH) && g_UIPanelCurrent->state == 0 &&            \
                          (ws_saved_ >= SCREEN_WIDTH || ws_saved_ <= MENU_PANEL_HIDDEN_X);                         \
          if (ws_shift_) {                                                                                         \
              g_UIPanelCurrent->pos.vx =                                                                           \
                  (s16)(ws_saved_ + ((ws_saved_ >= SCREEN_WIDTH) ? (ws_right_ - SCREEN_WIDTH) : (ws_left_ - 64))); \
          }                                                                                                        \
          (fn)();                                                                                                  \
          if (ws_shift_) {                                                                                         \
              g_UIPanelCurrent->pos.vx = ws_saved_;                                                                \
          }                                                                                                        \
      } while (0)

  #define VIEWPORT_PANEL_OFF_RIGHT()    (HOOK_VIEWPORT_RIGHT())
  #define VIEWPORT_PANEL_OFF_LEFT(x)    (HOOK_VIEWPORT_LEFT() < 0 ? (HOOK_VIEWPORT_LEFT() + (x) - 32) : (x))
  #define VIEWPORT_PANEL_STEP_X(step)   ((step) + (VIEWPORT_MAX_MARGIN() + 4) / 5)
  #define VIEWPORT_TEEPO_SHADE_START()  (HOOK_VIEWPORT_LEFT())
  #define VIEWPORT_TEEPO_SHADE_END(end) (HOOK_VIEWPORT_RIGHT() + ((end) - SCREEN_WIDTH))
  #define VIEWPORT_TEEPO_SHADE_STEP(step)                                                                       \
      (VIEWPORT_MAX_MARGIN() > 0 ? ((VIEWPORT_TEEPO_SHADE_END(0x191) - VIEWPORT_TEEPO_SHADE_START() + 40) / 41) \
                                 : (step))
  #define VIEWPORT_CORNER_LEFT_X(x)  (HOOK_VIEWPORT_LEFT() + (x))
  #define VIEWPORT_CORNER_RIGHT_X(x) (HOOK_VIEWPORT_RIGHT() - (SCREEN_WIDTH - (x)))
  #define VIEWPORT_PROPORTIONAL_X(x) (HOOK_VIEWPORT_LEFT() + ((HOOK_VIEWPORT_WIDTH() * (s32)(x)) / SCREEN_WIDTH))
  #define VIEWPORT_PILLAR_OFFSCREEN_X(sx)                                                    \
      ((s16)(sx) < HOOK_VIEWPORT_LEFT() - 0x14 || (s16)(sx) >= HOOK_VIEWPORT_RIGHT() + 0x15)

SEAM_HELPER static inline s32 DecompWs_TransitionPan(s32 screen_x, s32 left, s32 right, s32 margin, s32 full) {
    s32 min_x = left - margin;
    s32 max_x = right + margin;
    s32 span  = max_x - min_x;
    if (screen_x < min_x) {
        return 0;
    }
    if (screen_x > max_x) {
        return full;
    }
    return span > 0 ? ((screen_x - min_x) * full) / span : (full / 2);
}

  #define VIEWPORT_SE_TRANSITION_PAN(sx, pan)                                                                    \
      ((pan) = DecompWs_TransitionPan((sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SE_TRANSITION_X_MARGIN, \
                                      PERCENT_FULL))
  #define VIEWPORT_SE_PAN_DISTANCE(dist) DecompWs_ScaleWidth((dist), VIEWPORT_MAX_MARGIN(), SCREEN_WIDTH)

#endif /* native widescreen */

/* Vertical expansion is not supported by the current renderer. */
#define HOOK_VIEWPORT_TOP()    (0)
#define HOOK_VIEWPORT_BOTTOM() (SCREEN_HEIGHT)
#define HOOK_VIEWPORT_HEIGHT() (SCREEN_HEIGHT)

#endif /* HOOKS_VIEWPORT_H */
