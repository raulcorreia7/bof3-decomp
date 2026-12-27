#ifndef HOOKS_MODS_FIELD_H
#define HOOKS_MODS_FIELD_H

#include "hooks/mods/dispatch.h"

#if MATCHING

  #define HOOK_NOCLIP_ALLOW_STEP(step_x, step_y)         (0)
  #define HOOK_NOCLIP_ACTOR_STEP(step_x, step_y, result) ((void)0)
  #define HOOK_NOCLIP_PROBE_STEP(step_x, step_y)         ((void)0)
  #define HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS            , s32 stale_a2, s32 stale_a3
  #define HOOK_ROCK_CELL_BLOCKED_Y(y, stale_a3)                                              \
      (((stale_a3) &= HALF_MASK), ((stale_a3) |= (u16)(y) << 16), ((stale_a3) & 0xFFFF0000))
  #define HOOK_ROCK_CELL_EMPTY(ix, iy) (AREA_MAP_GRID_ROW(iy)[ix] == 0)

#else

SEAM_HELPER static inline int Hook_NoClipInBounds(s32 step_x, s32 step_y, s32 map_w, s32 map_h) {
    s32 cell_x = step_x >> 16;
    s32 cell_y = step_y >> 16;

    if (map_w < 3 || map_h < 3) {
        return 0;
    }
    return cell_x >= 1 && cell_x <= (map_w - 2) && cell_y >= 1 && cell_y <= (map_h - 2);
}

  #define HOOK_NOCLIP_ALLOW_STEP(step_x, step_y)                                                                   \
      (HOOK_VALUE(HOOK_NO_CLIP, 0) != 0 && g_Self == (void*)g_Game.members &&                                      \
       Hook_NoClipInBounds((s32)(step_x), (s32)(step_y), (s32)g_AreaMapBundle.width, (s32)g_AreaMapBundle.height))

SEAM_HELPER static inline int Hook_NoClipAllowsResult(u8 result) {
    return result != 2u && result != 4u && result != 5u;
}

  #define HOOK_NOCLIP_ACTOR_STEP(step_x, step_y, result)                                                             \
      do {                                                                                                           \
          s32 hook_sx__ = (s32)(step_x);                                                                             \
          s32 hook_sy__ = (s32)(step_y);                                                                             \
          if (Hook_NoClipAllowsResult((u8)((result) & BYTE_MASK)) && HOOK_NOCLIP_ALLOW_STEP(hook_sx__, hook_sy__)) { \
              Area_HeightRead(hook_sx__, hook_sy__);                                                                 \
              return 0;                                                                                              \
          }                                                                                                          \
      } while (0)

  #define HOOK_NOCLIP_PROBE_STEP(step_x, step_y)            \
      do {                                                  \
          if (HOOK_NOCLIP_ALLOW_STEP((step_x), (step_y))) { \
              return 0;                                     \
          }                                                 \
      } while (0)

  #define HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS
  #define HOOK_ROCK_CELL_BLOCKED_Y(y, stale_a3) ((s32)((u32)(u16)(y) << 16))
  #define HOOK_ROCK_CELL_EMPTY(ix, iy)                                                                    \
      (Seam_MapGridCell(AREA_MAP_GRID, (ix), (iy), AREA_MAP_BUNDLE->width, AREA_MAP_BUNDLE->height) == 0)

#endif

#endif /* HOOKS_MODS_FIELD_H */
