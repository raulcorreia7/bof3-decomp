#ifndef HOOKS_MODS_PARTY_H
#define HOOKS_MODS_PARTY_H

#include "hooks/mods/dispatch.h"

#if MATCHING

  #define HOOK_CAP_STAT_ADD(value, delta)                                ((void)0)
  #define HOOK_ADD_STAT_CAPPED(value, delta)                             ((void)0)
  #define HOOK_SCALE_STAT_CLAMP(scaled)                                  ((void)0)
  #define HOOK_CAN_CHANGE_PARTY_CHECK(retail_cond, area_id)              (retail_cond)
  #define HOOK_PARTY_COMPOSE_FALLBACK(a, b, c, result_out, missing_call) missing_call
  #define HOOK_PARTY_REBUILD_FIELD_ACTORS()                              ((void)0)
  #define HOOK_SCENE_SETUP_PARTY_OR_RECOVER(scene_id, target_step)       Scene_SetupParty((scene_id))
  #define HOOK_SCENE_WYNDIA_CASTLE_ENTRY(area_id, x, y, facing) Game_RequestAreaChange((area_id), (x), (y), (facing))
  #define HOOK_SCENE_WYNDIA_CASE22_RECOVER()                    ((void)0)

#else

SEAM_HELPER static inline int Hook_AddCappedStatValue(u16* value, s32 delta, u32 stat_limit) {
    u16 current = *value;
    u16 next;

    if ((current & 0xFFFFU) == stat_limit) {
        return 0;
    }
    next   = (u16)(current + delta);
    *value = next;
    if ((next & 0xFFFFU) >= stat_limit + 1) {
        *value = (u16)stat_limit;
    }
    return 1;
}

SEAM_HELPER static inline s16 Hook_AddStatValue(u16* value, s32 delta, u32 stat_limit) {
    u16 current = *value;
    u16 next;

    if (current != stat_limit) {
        next   = (u16)(current + delta);
        *value = next;
        if (next >= stat_limit + 1) {
            *value = (u16)stat_limit;
            return (s16)(stat_limit - current);
        }
    }
    return 0;
}

SEAM_HELPER static inline s32 Hook_ClampScaledStat(s32 scaled, s32 stat_limit) {
    return scaled >= stat_limit + 1 ? stat_limit : scaled;
}

  #define HOOK_CAP_STAT_ADD(value, delta)                                                                             \
      do {                                                                                                            \
          return Hook_AddCappedStatValue((value), (delta), (u32)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U))); \
      } while (0)

  #define HOOK_ADD_STAT_CAPPED(value, delta)                                                                    \
      do {                                                                                                      \
          return Hook_AddStatValue((value), (delta), (u32)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U))); \
      } while (0)

  #define HOOK_SCALE_STAT_CLAMP(scaled)                                                                     \
      do {                                                                                                  \
          (scaled) = Hook_ClampScaledStat((scaled), (s32)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 999))); \
      } while (0)

  #define HOOK_CAN_CHANGE_PARTY_CHECK(retail_cond, area_id)            \
      HOOK_VALUE(HOOK_CAN_CHANGE_PARTY, (retail_cond) != 0, (area_id))

SEAM_HELPER static inline int Hook_ApplyPartyComposeSlot(s32 slot, u8* result_out) {
    if (slot >= 0 && slot < 0xFF) {
        *result_out = (u8)slot;
        return 1;
    }
    return 0;
}

  #define HOOK_PARTY_COMPOSE_FALLBACK(a, b, c, result_out, missing_call)                                  \
      do {                                                                                                \
          if (!Hook_ApplyPartyComposeSlot((s32)HOOK_VALUE(HOOK_PARTY_COMPOSE_ARCHIVE, -1, (a), (b), (c)), \
                                          &(result_out))) {                                               \
              missing_call;                                                                               \
          }                                                                                               \
      } while (0)

SEAM_HELPER static inline void Hook_PartyClearTrailingFields(u8* flags, u8* mode, u8* step, u8* char_index, u8* char_id,
                                                             u8 blank_id) {
    *flags      = 0;
    *mode       = 0;
    *step       = 0;
    *char_index = 0;
    *char_id    = blank_id;
}

/* Scene_SetupParty returns 0 on success and 1 on party mismatch failure. */
SEAM_HELPER static inline void Hook_ApplySceneSetupRecovery(s32 setup_result, u8* script_state_out, u8 target_step) {
    if (setup_result != 0) {
        *script_state_out = target_step;
    }
}

/* Recover Wyndia Castle case 22 when the 0->15 cutscene handshake cannot start:
 * - flag 0x30 already set (re-entry before flag 0x22): scroll route 2 and King actor are skipped.
 * - leader_mode != 2 while script_var0 == 0: Scene_SetupParty(8) failed on a non-standard party. */
SEAM_HELPER static inline int Hook_ShouldRecoverWyndiaCase22(int flag30_set, u8 scroll_mode, u8 script_var0,
                                                             u8 leader_mode) {
    if (script_var0 != 0u) {
        return 0;
    }
    if (flag30_set != 0 && scroll_mode == 0u) {
        return 1;
    }
    if (leader_mode != 2u) {
        return 1;
    }
    return 0;
}

SEAM_HELPER static inline int Hook_IsSoloLeaderArea(u8 request_flags, u16 area_id, int flag_119_set,
                                                    u16 desert_area_id, u16 adult_camp_area_id) {
    if ((request_flags & 0x9u) != 0u) {
        return 1;
    }
    if (area_id == desert_area_id || area_id == adult_camp_area_id) {
        return 1;
    }
    if ((request_flags & 0x40u) != 0u && !flag_119_set) {
        return 1;
    }
    return 0;
}

SEAM_HELPER static inline void Hook_ReleaseScriptedPartyMember(u8* header_mode) {
    if (*header_mode == 2u) {
        *header_mode = 1u;
    }
}

SEAM_HELPER static inline void Hook_PartyInitFieldHeader(u8* flags, u8 occupied_flag, u8* char_index, u8 roster_slot,
                                                         u8* char_id_out, u8 char_id, u8* field_flags) {
    *flags       = occupied_flag;
    *char_index  = roster_slot;
    *char_id_out = char_id;
    *field_flags &= 0xFEu;
}

  #define HOOK_PARTY_REBUILD_FIELD_ACTORS()                                                                       \
      do {                                                                                                        \
          if (!Hook_IsSoloLeaderArea(LOBU(g_GameRequestFlags), LOHU(g_GameAreaId),                                \
                                     SYS_TestFlag(g_SaveData.scene_event_flags, 119u) != 0,                       \
                                     AREA_ID_DESERT_OF_DEATH_MAP, AREA_ID_ADULT_CAMP)) {                          \
              void* hook_saved_self__ = SELF(void);                                                               \
              s32   hook_slot__;                                                                                  \
              g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);                                                  \
              for (hook_slot__ = 0; hook_slot__ < PARTY_SLOT_COUNT; hook_slot__++) {                              \
                  PartyMember* hook_member__  = &g_Game.members[hook_slot__];                                     \
                  u8           hook_char_id__ = (hook_slot__ < g_Game.party_size)                                 \
                                                    ? g_SaveData.party.order[PARTY_ORDER_FIELD][hook_slot__]      \
                                                    : CHAR_ID_BLANK;                                              \
                  if (hook_char_id__ != CHAR_ID_BLANK) {                                                          \
                      int hook_was_empty__    = (hook_member__->header.flags & PARTY_MEMBER_FLAG_OCCUPIED) == 0u; \
                      u8  hook_roster_slot__  = ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, hook_char_id__, 0u);       \
                      hook_member__->chr      = g_SaveData.characters[hook_roster_slot__];                        \
                      Hook_PartyInitFieldHeader(&hook_member__->header.flags, PARTY_MEMBER_FLAG_OCCUPIED,         \
                                                &hook_member__->character_index, hook_roster_slot__,              \
                                                &hook_member__->chr.character_id, hook_char_id__,                 \
                                                &hook_member__->status.field.flags.unsigned_value);               \
                      if (hook_was_empty__ && hook_slot__ > 0) {                                                  \
                          hook_member__->pos         = g_Game.members[0].pos;                                     \
                          hook_member__->facing      = g_Game.members[0].facing;                                  \
                          hook_member__->draw_layer  = g_Game.members[0].draw_layer;                              \
                          hook_member__->scale_flag  = 0u;                                                        \
                          hook_member__->scale.x     = COORD_ONE;                                                 \
                          hook_member__->scale.y     = COORD_ONE;                                                 \
                          hook_member__->header.mode = 0u;                                                        \
                          hook_member__->header.step = 0u;                                                        \
                      }                                                                                           \
                      SELF_SET(hook_member__);                                                                    \
                      ((Actor*)hook_member__)->vars[2] = hook_slot__;                                             \
                      Party_MemberLoadSprite(hook_char_id__, (u8)hook_slot__);                                    \
                      Party_SetFieldFlagsByStatus();                                                              \
                      Script_Select(((Actor*)hook_member__)->direction);                                          \
                  } else {                                                                                        \
                      Hook_PartyClearTrailingFields(&hook_member__->header.flags, &hook_member__->header.mode,    \
                                                    &hook_member__->header.step, &hook_member__->character_index, \
                                                    &hook_member__->chr.character_id, CHAR_ID_BLANK);             \
                  }                                                                                               \
              }                                                                                                   \
              SELF_SET(hook_saved_self__);                                                                        \
          }                                                                                                       \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_OR_RECOVER(scene_id, target_step)                                    \
      Hook_ApplySceneSetupRecovery(Scene_SetupParty((scene_id)), &g_ScriptVars[0], (u8)(target_step))

  #define HOOK_SCENE_WYNDIA_CASTLE_ENTRY(area_id, x, y, facing)            \
      do {                                                                 \
          if (SYS_TestFlag(g_SceneFlags, 0x30) != 0) {                     \
              Game_ClearScriptActive();                                    \
              SCENARIO_RETURN_TO_START();                                  \
              Game_RequestAreaChange((area_id), (x), (y), FACING_UP_LEFT); \
          } else {                                                         \
              Game_RequestAreaChange((area_id), (x), (y), (facing));       \
          }                                                                \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE22_RECOVER()                                                                           \
      do {                                                                                                             \
          if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE && g_GameRequest == GAME_REQUEST_IDLE &&                           \
              Hook_ShouldRecoverWyndiaCase22(SYS_TestFlag(g_SceneFlags, 0x30) != 0, g_AreaScrollMode, g_ScriptVars[0], \
                                             g_Game.members[0].header.mode)) {                                         \
              void* hook_saved_self__ = SELF(void);                                                                    \
              s32   hook_slot__;                                                                                       \
              for (hook_slot__ = 0; hook_slot__ < PARTY_SLOT_COUNT; hook_slot__++) {                                   \
                  PartyMember* hook_member__ = &g_Game.members[hook_slot__];                                           \
                  if (hook_member__->header.mode == 2u) {                                                              \
                      Hook_ReleaseScriptedPartyMember(&hook_member__->header.mode);                                    \
                      hook_member__->header.step = 0u;                                                                 \
                      ((Actor*)hook_member__)->vars[0] = 0;                                                            \
                      ((Actor*)hook_member__)->vars[1] = 0;                                                            \
                      ((Actor*)hook_member__)->vars[3] = 0;                                                            \
                      ((Actor*)hook_member__)->option_flags = 0;                                                       \
                      hook_member__->status.field.flags.unsigned_value &= (u8)~0x04u;                                  \
                      SELF_SET(hook_member__);                                                                         \
                      Script_Request(((Actor*)hook_member__)->direction);                                              \
                  }                                                                                                    \
              }                                                                                                        \
              SELF_SET(hook_saved_self__);                                                                             \
              g_AreaScrollMode = 0u;                                                                                   \
              g_ScriptVars[0]  = 0xFu;                                                                                 \
          }                                                                                                            \
      } while (0)

#endif

#endif /* HOOKS_MODS_PARTY_H */
