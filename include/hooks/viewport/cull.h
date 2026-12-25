#ifndef HOOKS_VIEWPORT_CULL_H
#define HOOKS_VIEWPORT_CULL_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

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

#else /* native widescreen */

  #ifndef HOOK_VIEWPORT_LEFT
    #define HOOK_VIEWPORT_LEFT() (0)
  #endif
  #ifndef HOOK_VIEWPORT_RIGHT
    #define HOOK_VIEWPORT_RIGHT() (SCREEN_WIDTH)
  #endif
  #define HOOK_VIEWPORT_WIDTH() ((s32)HOOK_VIEWPORT_RIGHT() - (s32)HOOK_VIEWPORT_LEFT())

SEAM_HELPER static inline s32 DecompWs_MaxMargin(s32 left, s32 right, s32 width) {
    return -left > right - width ? -left : right - width;
}

  #define VIEWPORT_MAX_MARGIN() DecompWs_MaxMargin(HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)

  #ifndef VIEWPORT_RING_INSET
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

SEAM_HELPER static inline int DecompWs_MarginRecord(s32 index, s32 offset, s32 retail, int world, s32 columns) {
    s32 column = index + offset;
    if (world) {
        retail = retail < 2 ? 0 : retail - 2;
    }
    return column < retail || column >= columns - retail;
}

  #define VIEWPORT_EXPAND_RING(inset) ((inset) = VIEWPORT_RING_INSET(inset))

  #define VIEWPORT_DRAW_RECORD(data, x, y, index, offset)                                                      \
      do {                                                                                                     \
          u8*              ws_cells__ = (data);                                                                \
          CellDrawCallback ws_draw__  = g_AreaCellDrawHandlers[ws_cells__[3]];                                 \
          int              ws_margin__ =                                                                       \
              ws_draw__ == Area_DrawCellPlume &&                                                               \
              DecompWs_MarginRecord((index), (offset), g_AreaRingInset,                                        \
                                    g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP, AREA_CELL_GRID_COLS); \
          ws_draw__(ws_margin__ ? NULL : ws_cells__, (x), (y));                                                \
      } while (0)

  #define VIEWPORT_PLUME_JITTER(data, x, y, layer)                                                              \
      ((data) ? RANDOM_MASK(3) : (s32)((g_FrameCount / 2 + (layer) * 3 + (u32)(x) / 128 + (u32)(y) / 128) & 3))

SEAM_HELPER static inline int DecompWs_OutsideX(s32 x, s32 pad_l, s32 pad_r, s32 left, s32 right) {
    return x < left - pad_l || x > right + pad_r;
}

SEAM_HELPER static inline int DecompWs_OutsideCellEx(s32 x, s32 left, s32 right, s32 width, int rotated) {
    s32 pad = (left < 0 || right > width || rotated) ? (160 + DecompWs_MaxMargin(left, right, width) / 4) : 50;
    return DecompWs_OutsideX(x, pad, pad, left, right);
}

SEAM_HELPER static inline int DecompWs_OutsideCell(s32 x, s32 left, s32 right, s32 width) {
    return DecompWs_OutsideCellEx(x, left, right, width, 0);
}

SEAM_HELPER static inline int DecompWs_OutsideCellY(s32 y, s32 height) {
    return y < -320 || y > height + 240;
}

  #define VIEWPORT_CELL_CULL_X(sx)                                                               \
      DecompWs_OutsideCellEx((sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH,    \
                             (g_AreaCameraAngle.vz != ANGLE_45 || g_AreaCameraAngle.vx != -682))
  #define VIEWPORT_CELL_CULL_Y(sy) DecompWs_OutsideCellY((s16)(sy), SCREEN_HEIGHT)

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

  #define VIEWPORT_CULL(actor, off_actor, sx, sy, pad_r, pad_l, pad_b, pad_t)                                 \
      do {                                                                                                    \
          s32 ws_x__      = (sx);                                                                             \
          s32 ws_y__      = (s16)(sy);                                                                        \
          s32 ws_pad_r__  = (pad_r);                                                                          \
          s32 ws_pad_l__  = (pad_l);                                                                          \
          s32 ws_pad_b__  = (pad_b);                                                                          \
          s32 ws_pad_t__  = (pad_t);                                                                          \
          s32 ws_left__   = HOOK_VIEWPORT_LEFT();                                                             \
          s32 ws_right__  = HOOK_VIEWPORT_RIGHT();                                                            \
          s32 ws_margin__ = DecompWs_MaxMargin(ws_left__, ws_right__, SCREEN_WIDTH);                          \
          s32 ws_wide__   = (ws_left__ < 0 || ws_right__ > SCREEN_WIDTH);                                     \
          s32 ws_ex__     = ws_wide__ ? (0x60 + ws_margin__ / 4) : 0;                                         \
          s32 ws_ey__     = ws_wide__ ? 0x40 : 0;                                                             \
          int ws_out_y__  = ws_y__ < -ws_pad_t__ || ws_y__ > SCREEN_HEIGHT + ws_pad_b__;                      \
          int ws_draw_y__ = ws_y__ < -ws_pad_t__ - ws_ey__ || ws_y__ > SCREEN_HEIGHT + ws_pad_b__ + ws_ey__;  \
          if (ws_out_y__ || DecompWs_OutsideX(ws_x__, ws_pad_l__, ws_pad_r__, 0, SCREEN_WIDTH)) {             \
              (off_actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                              \
          } else {                                                                                            \
              (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                 \
          }                                                                                                   \
          if (ws_draw_y__ ||                                                                                  \
              DecompWs_OutsideX(ws_x__, ws_pad_l__ + ws_ex__, ws_pad_r__ + ws_ex__, ws_left__, ws_right__)) { \
              return;                                                                                         \
          }                                                                                                   \
      } while (0)
  #define VIEWPORT_SPRITE_CULL(actor, sx, sy) VIEWPORT_CULL(actor, actor, (s16)(sx), sy, 0x40, 0x40, 0x40, 0x40)
  #define VIEWPORT_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)    \
      VIEWPORT_CULL(actor, SELF(Actor), x, sy, pad_r, pad_l, pad_b, pad_t)

SEAM_HELPER static inline int DecompWs_ClampCellRow(s32* row, s32 limit, int wide_or_rot) {
    if (wide_or_rot) {
        if (*row >= -48 && *row < limit + 48) {
            if (*row < 0) {
                *row = 0;
            } else if (*row >= limit - 1) {
                *row = limit - 2;
            }
            return 1;
        }
        return 0;
    }
    return (u32)(*row) < (u32)limit;
}

  #define VIEWPORT_CELL_ROW_IN_RANGE(count)                                                      \
      DecompWs_ClampCellRow(&(count), AREA_CELL_GRID_ROWS,                                       \
                            (HOOK_VIEWPORT_LEFT() < 0 || HOOK_VIEWPORT_RIGHT() > SCREEN_WIDTH || \
                             g_AreaCameraAngle.vz != ANGLE_45 || g_AreaCameraAngle.vx != -682))

SEAM_HELPER static inline u16 DecompWs_ActorSortRowKey(s32 row) {
    if (row >= -48 && row <= 0x36 + 48) {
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
          s32 ws_row__ = (s16)(task)->sort_key;             \
          if ((u16)ws_row__ >= 0x37) {                      \
              (task)->header.flags |= ACTOR_FLAG_OFFSCREEN; \
          }                                                 \
          if (ws_row__ < -48 || ws_row__ >= 0x37 + 48) {    \
              return;                                       \
          }                                                 \
          if (ws_row__ < 0) {                               \
              ws_row__ = 0;                                 \
          } else if (ws_row__ >= 0x37) {                    \
              ws_row__ = 0x36;                              \
          }                                                 \
          (sort) = (u16)ws_row__ << 8;                      \
      } while (0)

#endif /* native widescreen */

#endif /* HOOKS_VIEWPORT_CULL_H */
