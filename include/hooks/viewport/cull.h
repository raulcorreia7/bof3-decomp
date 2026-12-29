#ifndef HOOKS_VIEWPORT_CULL_H
#define HOOKS_VIEWPORT_CULL_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/safe_math.h"
#include "platform/types.h"

#ifndef VIEWPORT_CAMERA_DEFAULT_PITCH
  #define VIEWPORT_CAMERA_DEFAULT_PITCH (-682)
#endif
#ifndef VIEWPORT_EXT_ROT_MIN_COLS
  #define VIEWPORT_EXT_ROT_MIN_COLS 16
#endif
#ifndef VIEWPORT_EXT_MAX_PAD_COLS
  #define VIEWPORT_EXT_MAX_PAD_COLS 28
#endif
#ifndef VIEWPORT_EXT_ROT_MIN_ROWS
  #define VIEWPORT_EXT_ROT_MIN_ROWS 28
#endif
#ifndef VIEWPORT_EXT_MAX_PAD_ROWS
  #define VIEWPORT_EXT_MAX_PAD_ROWS 48
#endif
#ifndef VIEWPORT_CELL_LAST_SLICE
  #define VIEWPORT_CELL_LAST_SLICE 55
#endif
#ifndef VIEWPORT_CELL_MAX_DRAW_ROW
  #define VIEWPORT_CELL_MAX_DRAW_ROW 54
#endif
#ifndef VIEWPORT_CELL_MAX_COL
  #define VIEWPORT_CELL_MAX_COL 27
#endif
#ifndef VIEWPORT_NEAR_PLANE_SZ
  #define VIEWPORT_NEAR_PLANE_SZ 16
#endif
#ifndef VIEWPORT_ZOOM_PAD_DIV
  #define VIEWPORT_ZOOM_PAD_DIV 300
#endif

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
  #define VIEWPORT_ACTOR_SORT_ROW_KEY(actor, offset) Shl32((actor)->sort_key + (offset), 8)
  #define VIEWPORT_GRID_ACTOR_SORT_OR_CULL(task, sort)  \
      if ((u16)(task)->sort_key >= 0x37) {              \
          (task)->header.flags |= ACTOR_FLAG_OFFSCREEN; \
          return;                                       \
      }                                                 \
      (sort) = (u16)(task)->sort_key << 8

#else /* native widescreen */

  #ifndef HOOK_VIEWPORT_LEFT
    #define HOOK_VIEWPORT_LEFT() (0)
  #endif
  #ifndef HOOK_VIEWPORT_RIGHT
    #define HOOK_VIEWPORT_RIGHT() (SCREEN_WIDTH)
  #endif
  #define HOOK_VIEWPORT_WIDTH() ((s32)HOOK_VIEWPORT_RIGHT() - (s32)HOOK_VIEWPORT_LEFT())

PORT_HELPER static inline s32 DecompWs_MaxMargin(s32 left, s32 right, s32 width) {
    return MaxS32(-left, right - width);
}

  #define VIEWPORT_MAX_MARGIN() DecompWs_MaxMargin(HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)

  #ifndef VIEWPORT_RING_INSET
PORT_HELPER static inline s32 DecompWs_RingInset(s32 inset, s32 margin) {
    s32 cells;
    if (margin <= 0) {
        return inset;
    }
    cells = (margin + 127) / 20;
    return inset > cells ? inset - cells : 0;
}

    #define VIEWPORT_RING_INSET(inset) DecompWs_RingInset((inset), VIEWPORT_MAX_MARGIN())
  #endif

PORT_HELPER static inline int DecompWs_MarginRecord(s32 index, s32 offset, s32 retail, int world, s32 columns) {
    s32 column = index + offset;
    if (world) {
        retail = MaxS32(retail - 2, 0);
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

PORT_HELPER static inline int DecompWs_OutsideX(s32 x, s32 pad_l, s32 pad_r, s32 left, s32 right) {
    return x < left - pad_l || x > right + pad_r;
}

PORT_HELPER static inline int DecompWs_OutsideCellEx(s32 x, s32 left, s32 right, s32 width, int rotated) {
    s32 pad = (left < 0 || right > width || rotated) ? (160 + DecompWs_MaxMargin(left, right, width) / 4) : 50;
    return DecompWs_OutsideX(x, pad, pad, left, right);
}

PORT_HELPER static inline int DecompWs_OutsideCell(s32 x, s32 left, s32 right, s32 width) {
    return DecompWs_OutsideCellEx(x, left, right, width, 0);
}

PORT_HELPER static inline int DecompWs_OutsideCellY(s32 y, s32 height) {
    return y < -320 || y > height + 240;
}

  #define VIEWPORT_CELL_CULL_X(sx)                                                               \
      DecompWs_OutsideCellEx((sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH,    \
                             (g_AreaCameraAngle.vz != ANGLE_45 || g_AreaCameraAngle.vx != -682))
  #define VIEWPORT_CELL_CULL_Y(sy) DecompWs_OutsideCellY((s16)(sy), SCREEN_HEIGHT)

PORT_HELPER static inline int DecompWs_PartVisibleX(s32 x, s32 pad, s32 left, s32 right, s32 width) {
    s32 pad_eff;
    if (left < 0 || right > width) {
        s32 base = pad > 0xA0 ? pad : 0xA0;
        pad_eff  = base + DecompWs_MaxMargin(left, right, width) / 4;
    } else {
        pad_eff = pad > 0x60 ? pad : 0x60;
    }
    return !DecompWs_OutsideX(x, pad_eff, pad_eff, left, right);
}

PORT_HELPER static inline int DecompWs_PartVisibleY(s32 y, s32 height) {
    return y >= -256 && y <= height + 200;
}

  #define VIEWPORT_PART_VISIBLE_X(sx, pad, limit)                                                        \
      DecompWs_PartVisibleX((s16)(sx), (pad), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)
  #define VIEWPORT_PART_VISIBLE_Y(sy, pad_t, limit)    DecompWs_PartVisibleY((s16)(sy), SCREEN_HEIGHT)
  #define VIEWPORT_SPRITE_PAIR_VISIBLE_Y(y_bot, y_top) (((s16)(y_bot) >= -256) && ((s16)(y_top) <= SCREEN_HEIGHT + 200))

PORT_HELPER static inline int DecompWs_OutsideScene(s32 x, s32 left, s32 right, s32 width) {
    s32 pad = (left < 0 || right > width) ? (0xA0 + DecompWs_MaxMargin(left, right, width) / 4) : 0x3C;
    return DecompWs_OutsideX(x, pad, pad, left, right);
}

PORT_HELPER static inline int DecompWs_OutsideSceneY(s32 y, s32 height) {
    return y < -256 || y > height + 200;
}

  #define VIEWPORT_SCENE_CULL_X(sx)                                                               \
      DecompWs_OutsideScene((s16)(sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)
  #define VIEWPORT_SCENE_CULL_Y(sy) DecompWs_OutsideSceneY((s16)(sy), SCREEN_HEIGHT)

PORT_HELPER static inline int DecompWs_CullState(s32 x, s32 y, s32 pad_r, s32 pad_l, s32 pad_b, s32 pad_t, s32 left,
                                                 s32 right, s32 screen_w, s32 screen_h) {
    s32 margin = DecompWs_MaxMargin(left, right, screen_w);
    int wide   = (left < 0 || right > screen_w);
    s32 ex     = wide ? (0x60 + margin / 4) : 0;
    s32 ey     = wide ? 0x40 : 0;
    int off    = (y < -pad_t || y > screen_h + pad_b) || DecompWs_OutsideX(x, pad_l, pad_r, 0, screen_w);
    int culled =
        (y < -pad_t - ey || y > screen_h + pad_b + ey) || DecompWs_OutsideX(x, pad_l + ex, pad_r + ex, left, right);

    return (off ? 1 : 0) | (culled ? 2 : 0);
}

  #define VIEWPORT_CULL(actor, off_actor, sx, sy, pad_r, pad_l, pad_b, pad_t)                               \
      do {                                                                                                  \
          int ws_cull__ =                                                                                   \
              DecompWs_CullState((sx), (s16)(sy), (pad_r), (pad_l), (pad_b), (pad_t), HOOK_VIEWPORT_LEFT(), \
                                 HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH, SCREEN_HEIGHT);                       \
          if (ws_cull__ & 1) {                                                                              \
              (off_actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                            \
          } else {                                                                                          \
              (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                               \
          }                                                                                                 \
          if (ws_cull__ & 2) {                                                                              \
              return;                                                                                       \
          }                                                                                                 \
      } while (0)
  #define VIEWPORT_SPRITE_CULL(actor, sx, sy) VIEWPORT_CULL(actor, actor, (s16)(sx), sy, 0x40, 0x40, 0x40, 0x40)
  #define VIEWPORT_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)    \
      VIEWPORT_CULL(actor, SELF(Actor), x, sy, pad_r, pad_l, pad_b, pad_t)

PORT_HELPER static inline int DecompWs_ClampCellRow(s32* row, s32 limit, int wide_or_rot) {
    if (wide_or_rot) {
        if (*row >= -VIEWPORT_EXT_MAX_PAD_ROWS && *row < limit + VIEWPORT_EXT_MAX_PAD_ROWS) {
            *row = ClampS32(*row, 0, limit - 2);
            return 1;
        }
        return 0;
    }
    return (u32)(*row) < (u32)limit;
}

  #define VIEWPORT_CELL_ROW_IN_RANGE(count)                                                      \
      DecompWs_ClampCellRow(&(count), AREA_CELL_GRID_ROWS,                                       \
                            (HOOK_VIEWPORT_LEFT() < 0 || HOOK_VIEWPORT_RIGHT() > SCREEN_WIDTH || \
                             g_AreaCameraAngle.vz != ANGLE_45 ||                                 \
                             g_AreaCameraAngle.vx != VIEWPORT_CAMERA_DEFAULT_PITCH))

PORT_HELPER static inline u16 DecompWs_ActorSortRowKey(s32 row) {
    if (row >= -VIEWPORT_EXT_MAX_PAD_ROWS && row <= VIEWPORT_CELL_MAX_DRAW_ROW + VIEWPORT_EXT_MAX_PAD_ROWS) {
        row = ClampS32(row, 0, VIEWPORT_CELL_MAX_DRAW_ROW);
    }
    return (u16)Shl32(row, 8);
}

  #define VIEWPORT_ACTOR_SORT_ROW_KEY(actor, offset)                        \
      DecompWs_ActorSortRowKey((s32)(s16)(actor)->sort_key + (s32)(offset))

PORT_HELPER static inline int DecompWs_GridActorSortOrCull(s32 raw_row, u8* flags, u8 offscreen_flag, u16* sort_out) {
    if ((u16)raw_row >= (u16)VIEWPORT_CELL_LAST_SLICE) {
        *flags |= offscreen_flag;
    }
    if (raw_row < -VIEWPORT_EXT_MAX_PAD_ROWS || raw_row >= VIEWPORT_CELL_LAST_SLICE + VIEWPORT_EXT_MAX_PAD_ROWS) {
        return 1;
    }
    *sort_out = (u16)ClampS32(raw_row, 0, VIEWPORT_CELL_MAX_DRAW_ROW) << 8;
    return 0;
}

  #define VIEWPORT_GRID_ACTOR_SORT_OR_CULL(task, sort)                                                         \
      do {                                                                                                     \
          u16 ws_sort__;                                                                                       \
          if (DecompWs_GridActorSortOrCull((s16)(task)->sort_key, &(task)->header.flags, ACTOR_FLAG_OFFSCREEN, \
                                           &ws_sort__)) {                                                      \
              return;                                                                                          \
          }                                                                                                    \
          (sort) = ws_sort__;                                                                                  \
      } while (0)

#endif /* native widescreen */

#endif /* HOOKS_VIEWPORT_CULL_H */
