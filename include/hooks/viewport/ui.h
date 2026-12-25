#ifndef HOOKS_VIEWPORT_UI_H
#define HOOKS_VIEWPORT_UI_H

#include "hooks/viewport/cull.h"
#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

#ifndef HOOK_UI_PANEL_UPDATE_BEGIN
  #define HOOK_UI_PANEL_UPDATE_BEGIN() ((void)0)
#endif
#ifndef HOOK_UI_PANEL_UPDATE_END
  #define HOOK_UI_PANEL_UPDATE_END() ((void)0)
#endif

#if TARGET_PSX || !DECOMP_FEATURE_WIDESCREEN

  #define VIEWPORT_EXPAND_TILE(tile)                               ((void)0)
  #define VIEWPORT_CLOUD_START()                                   (0)
  #define VIEWPORT_CLOUD_END(end)                                  (end)
  #define VIEWPORT_SCROLLED_PAST(retail, right)                    (retail)
  #define HOOK_VIEWPORT_PANORAMA()                                 ((void)0)
  #define VIEWPORT_LEFT_IF(cond, val)                              (val)
  #define VIEWPORT_RIGHT_IF(cond, val)                             (val)
  #define VIEWPORT_VIGNETTE_INIT_OUTER_X()                         (400)
  #define VIEWPORT_VIGNETTE_OUTER_RX()                             (240)
  #define VIEWPORT_VIGNETTE_FILL_MARGINS(layer)                    ((void)0)
  #define VIEWPORT_RING_MAX_RADIUS(r)                              (r)
  #define VIEWPORT_ARENA_RADIUS(r)                                 (r)
  #define VIEWPORT_IRIS_OUTER_RADIUS(r)                            (r)
  #define VIEWPORT_ENDING_SNAPSHOT_MARGINS(semi, c)                ((void)0)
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

  #define VIEWPORT_EXPAND_TILE(tile)                                                           \
      do {                                                                                     \
          TILE* ws_tile__ = (tile);                                                            \
          if (ws_tile__->x0 == 0 && ws_tile__->w >= SCREEN_WIDTH) {                            \
              s32 ws_left__ = HOOK_VIEWPORT_LEFT();                                            \
              ws_tile__->x0 = ws_left__;                                                       \
              ws_tile__->w  = ws_tile__->w + HOOK_VIEWPORT_RIGHT() - ws_left__ - SCREEN_WIDTH; \
          }                                                                                    \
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
  #define VIEWPORT_VIGNETTE_FILL_MARGINS(layer)                                      \
      do {                                                                           \
          s32 ws_left__   = HOOK_VIEWPORT_LEFT();                                    \
          s32 ws_right__  = HOOK_VIEWPORT_RIGHT();                                   \
          s32 ws_margin__ = DecompWs_MaxMargin(ws_left__, ws_right__, SCREEN_WIDTH); \
          if (ws_margin__ > 0) {                                                     \
              s32   ws_edge_l__ = SCREEN_HALF_WIDTH - (240 + ws_margin__);           \
              s32   ws_edge_r__ = SCREEN_HALF_WIDTH + (240 + ws_margin__);           \
              TILE* ws_tile__;                                                       \
              if (ws_left__ < ws_edge_l__) {                                         \
                  ws_tile__ = GFX_CURSOR(TILE);                                      \
                  SetTile(ws_tile__);                                                \
                  PSX_SET_SEMI_TRANSPARENT(ws_tile__);                               \
                  setXY0(ws_tile__, ws_left__, 0);                                   \
                  setWH(ws_tile__, ws_edge_l__ - ws_left__, SCREEN_HEIGHT);          \
                  setRGB0(ws_tile__, 255, 255, 255);                                 \
                  GFX_AddPrim((layer), sizeof(TILE));                                \
              }                                                                      \
              if (ws_right__ > ws_edge_r__) {                                        \
                  ws_tile__ = GFX_CURSOR(TILE);                                      \
                  SetTile(ws_tile__);                                                \
                  PSX_SET_SEMI_TRANSPARENT(ws_tile__);                               \
                  setXY0(ws_tile__, ws_edge_r__, 0);                                 \
                  setWH(ws_tile__, ws_right__ - ws_edge_r__, SCREEN_HEIGHT);         \
                  setRGB0(ws_tile__, 255, 255, 255);                                 \
                  GFX_AddPrim((layer), sizeof(TILE));                                \
              }                                                                      \
          }                                                                          \
      } while (0)
  #define VIEWPORT_RING_MAX_RADIUS(r)   ((r) + VIEWPORT_MAX_MARGIN() * 2)
  #define VIEWPORT_ARENA_RADIUS(r)      DecompWs_ScaleWidth((r), VIEWPORT_MAX_MARGIN(), SCREEN_WIDTH)
  #define VIEWPORT_IRIS_OUTER_RADIUS(r) DecompWs_ScaleWidth((r), VIEWPORT_MAX_MARGIN(), SCREEN_WIDTH)
  #define VIEWPORT_ENDING_SNAPSHOT_MARGINS(semi, c)                           \
      do {                                                                    \
          if ((u8)(semi) == 0) {                                              \
              s32   ws_left__  = HOOK_VIEWPORT_LEFT();                        \
              s32   ws_right__ = HOOK_VIEWPORT_RIGHT();                       \
              TILE* ws_tile__;                                                \
              if (ws_left__ < 0) {                                            \
                  ws_tile__ = GFX_CURSOR(TILE);                               \
                  SetTile(ws_tile__);                                         \
                  SetSemiTrans(ws_tile__, 0);                                 \
                  setXY0(ws_tile__, ws_left__, 0);                            \
                  setWH(ws_tile__, -ws_left__, SCREEN_HEIGHT);                \
                  setRGB0(ws_tile__, 0, 0, 0);                                \
                  GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));          \
              }                                                               \
              if (ws_right__ > SCREEN_WIDTH) {                                \
                  ws_tile__ = GFX_CURSOR(TILE);                               \
                  SetTile(ws_tile__);                                         \
                  SetSemiTrans(ws_tile__, 0);                                 \
                  setXY0(ws_tile__, SCREEN_WIDTH, 0);                         \
                  setWH(ws_tile__, ws_right__ - SCREEN_WIDTH, SCREEN_HEIGHT); \
                  setRGB0(ws_tile__, 0, 0, 0);                                \
                  GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));          \
              }                                                               \
          }                                                                   \
      } while (0)

  #define VIEWPORT_WORLDMAP_CLOUD_RANGE(range) ((range) + (VIEWPORT_MAX_MARGIN() + 15) / 16)
  #define VIEWPORT_WORLDMAP_CLOUD_SUBMIT(depth, flag, layer, size)                \
      do {                                                                        \
          if ((depth) > 0 && (((u32)(flag) & ((1u << 31) | (1u << 17))) == 0u)) { \
              GFX_AddPrim((layer), (size));                                       \
          }                                                                       \
      } while (0)

  #define VIEWPORT_DISPATCH_UI_PANEL(fn)                                                                               \
      do {                                                                                                             \
          s32 ws_left__  = HOOK_VIEWPORT_LEFT();                                                                       \
          s32 ws_right__ = HOOK_VIEWPORT_RIGHT();                                                                      \
          s16 ws_saved__ = g_UIPanelCurrent->pos.vx;                                                                   \
          int ws_shift__ = (ws_left__ < 0 || ws_right__ > SCREEN_WIDTH) && g_UIPanelCurrent->state == 0 &&             \
                           (ws_saved__ >= SCREEN_WIDTH || ws_saved__ <= MENU_PANEL_HIDDEN_X);                          \
          if (ws_shift__) {                                                                                            \
              g_UIPanelCurrent->pos.vx =                                                                               \
                  (s16)(ws_saved__ + ((ws_saved__ >= SCREEN_WIDTH) ? (ws_right__ - SCREEN_WIDTH) : (ws_left__ - 64))); \
          }                                                                                                            \
          (fn)();                                                                                                      \
          if (ws_shift__) {                                                                                            \
              g_UIPanelCurrent->pos.vx = ws_saved__;                                                                   \
          }                                                                                                            \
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

#endif /* HOOKS_VIEWPORT_UI_H */
