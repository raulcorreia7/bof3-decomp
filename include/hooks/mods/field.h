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
  #define HOOK_ROCK_CELL_EMPTY(ix, iy)                       (AREA_MAP_GRID_ROW(iy)[ix] == 0)
  #define HOOK_WALK_SPEED_INDEX(raw_speed, actor, free_flag) (raw_speed)
  #define HOOK_ENCOUNTER_ROLL_FORMATION(packed_out, count_out)                                    \
      (packed_out) = PSX_PACK_ADDR(&ENCOUNTER_FORMATIONS[Area_EncounterPick() & BYTE_MASK]);      \
      (count_out)  = Area_EncounterRollEnemies(PSX_UNPACK_ADDR(EncounterFormation, (packed_out)))
  #define HOOK_BGM_START_RESOLVE(bgm_id, body)      body
  #define HOOK_BGM_VALIDATE_OR_RETURN(id, ret_stmt) ((void)0)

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
  #define HOOK_WALK_SPEED_INDEX(raw_speed, actor, free_flag)                                         \
      ((u8)ClampS32((s32)HOOK_VALUE(HOOK_WALK_SPEED, (raw_speed), (actor), (free_flag) != 0), 1, 5))
  #define HOOK_ENCOUNTER_ROLL_FORMATION(packed_out, count_out)                                       \
      do {                                                                                           \
          EncounterFormation* hook_form__ = &ENCOUNTER_FORMATIONS[Area_EncounterPick() & BYTE_MASK]; \
          (packed_out)                    = PSX_PACK_ADDR(hook_form__);                              \
          (count_out)                     = Area_EncounterRollEnemies(hook_form__);                  \
      } while (0)

  #if PSX_ABI
    #define HOOK_BGM_START_RESOLVE(bgm_id, body)      body
    #define HOOK_BGM_VALIDATE_OR_RETURN(id, ret_stmt) ((void)0)
  #else
SEAM_HELPER static inline u8* Hook_BGMStartResolvedFlag(void) {
    static u8 s_bgm_resolved = 0u;
    return &s_bgm_resolved;
}

    #define HOOK_BGM_START_RESOLVE(bgm_id, body)                        \
        do {                                                            \
            s32 hook_bgm__ = (s32)HOOK_VALUE(HOOK_BGM_TRACK, (bgm_id)); \
            if (hook_bgm__ < 0 || hook_bgm__ >= BGM_TRACK_COUNT) {      \
                return;                                                 \
            }                                                           \
            (bgm_id)                     = (u8)hook_bgm__;              \
            *Hook_BGMStartResolvedFlag() = 1u;                          \
            body;                                                       \
            *Hook_BGMStartResolvedFlag() = 0u;                          \
        } while (0)

    #define HOOK_BGM_VALIDATE_OR_RETURN(id, ret_stmt)                     \
        do {                                                              \
            s32 hook_bgm__ = (s32)(id);                                   \
            if (*Hook_BGMStartResolvedFlag() == 0u) {                     \
                hook_bgm__ = (s32)HOOK_VALUE(HOOK_BGM_TRACK, hook_bgm__); \
            }                                                             \
            if (hook_bgm__ < 0 || hook_bgm__ >= BGM_TRACK_COUNT) {        \
                ret_stmt;                                                 \
            }                                                             \
            (id) = hook_bgm__;                                            \
        } while (0)
  #endif

#endif

#endif /* HOOKS_MODS_FIELD_H */
