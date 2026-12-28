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

SEAM_HELPER static inline int Hook_NoClipTryActorStep(int allow, u8 result, s32 step_x, s32 step_y,
                                                      s16 (*height_read)(s32, s32)) {
    if (Hook_NoClipAllowsResult(result) && allow != 0) {
        if (height_read != NULL) {
            (void)height_read(step_x, step_y);
        }
        return 1;
    }
    return 0;
}

  #define HOOK_NOCLIP_ACTOR_STEP(step_x, step_y, result)                                                  \
      if (Hook_NoClipTryActorStep(HOOK_NOCLIP_ALLOW_STEP((step_x), (step_y)), (u8)((result) & BYTE_MASK), \
                                  (s32)(step_x), (s32)(step_y), Area_HeightRead))                         \
      return 0

  #define HOOK_NOCLIP_PROBE_STEP(step_x, step_y)      \
      if (HOOK_NOCLIP_ALLOW_STEP((step_x), (step_y))) \
      return 0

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

SEAM_HELPER static inline int Hook_BGMStartBegin(s32 filtered_id, s32 track_count, u8* out_id, u8* resolved_flag) {
    if (filtered_id < 0 || filtered_id >= track_count || out_id == NULL || resolved_flag == NULL) {
        return 0;
    }
    *out_id        = (u8)filtered_id;
    *resolved_flag = 1u;
    return 1;
}

SEAM_HELPER static inline void Hook_BGMStartEnd(u8* resolved_flag) {
    if (resolved_flag != NULL) {
        *resolved_flag = 0u;
    }
}

SEAM_HELPER static inline int Hook_BGMValidateId(s32 id, s32 track_count, s32* out_id) {
    if (id < 0 || id >= track_count || out_id == NULL) {
        return 0;
    }
    *out_id = id;
    return 1;
}

    #define HOOK_BGM_START_RESOLVE(bgm_id, body)                                                      \
        if (Hook_BGMStartBegin((s32)HOOK_VALUE(HOOK_BGM_TRACK, (bgm_id)), BGM_TRACK_COUNT, &(bgm_id), \
                               Hook_BGMStartResolvedFlag())) {                                        \
            body;                                                                                     \
            Hook_BGMStartEnd(Hook_BGMStartResolvedFlag());                                            \
        } else {                                                                                      \
            return;                                                                                   \
        }

    #define HOOK_BGM_VALIDATE_OR_RETURN(id, ret_stmt)                                                           \
        if (!Hook_BGMValidateId(*Hook_BGMStartResolvedFlag() == 0u ? (s32)HOOK_VALUE(HOOK_BGM_TRACK, (s32)(id)) \
                                                                   : (s32)(id),                                 \
                                BGM_TRACK_COUNT, &(id))) {                                                      \
            ret_stmt;                                                                                           \
        }
  #endif

#endif

#endif /* HOOKS_MODS_FIELD_H */
