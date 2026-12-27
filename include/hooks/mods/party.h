#ifndef HOOKS_MODS_PARTY_H
#define HOOKS_MODS_PARTY_H

#include "hooks/mods/dispatch.h"

#define HOOK_EMI_HINT_MASK 0x7Fu

#if MATCHING

  #define HOOK_CAP_STAT_ADD(value, delta)                                ((void)0)
  #define HOOK_ADD_STAT_CAPPED(value, delta)                             ((void)0)
  #define HOOK_SCALE_STAT_CLAMP(scaled)                                  ((void)0)
  #define HOOK_CAN_CHANGE_PARTY_CHECK(retail_cond, area_id)              (retail_cond)
  #define HOOK_PARTY_COMPOSE_FALLBACK(a, b, c, result_out, missing_call) missing_call
  #define HOOK_PARTY_REBUILD_FIELD_ACTORS()                              ((void)0)
  #define HOOK_SCENE_SETUP_PARTY_OR_RECOVER(scene_id, target_step)       Scene_SetupParty((scene_id))
  #define HOOK_SCENE_WYNDIA_CASE20_PREPARE()                             ((void)0)
  #define HOOK_SCENE_WYNDIA_CASE40_PREPARE()                             ((void)0)
  #define HOOK_SCENE_WYNDIA_CASE50_PREPARE()                             ((void)0)
  #define HOOK_SCENE_WYNDIA_CASTLE_ENTRY(area_id, x, y, facing) Game_RequestAreaChange((area_id), (x), (y), (facing))
  #define HOOK_SCENE_WYNDIA_CASE22_RECOVER()                    ((void)0)
  #define HOOK_SCENE_ANGEL_TOWER_SETUP(next_stmt) \
      Scene_SetupParty(2);                        \
      g_ScriptVars[0] = 0x20;                     \
      next_stmt
  #define HOOK_SCENE_WYNDIA_CASE120_SETUP(next_stmt) \
      next_stmt;                                     \
      Scene_SetupParty(2)
  #define HOOK_SCENE_CASTLE_TALK_SETUP()                            Scene_SetupParty(1)
  #define HOOK_GAME_ENTER_AREA_SETUP_PARTY(scene_id)                Scene_SetupParty((scene_id))
  #define HOOK_PARTY_ARCHIVE_MEMBER_PTR(idx, retail_expr)           (retail_expr)
  #define HOOK_PARTY_ARCHIVE_MEMBER_ID(idx, slot, retail_expr)      (retail_expr)
  #define HOOK_EMI_LOAD_DRAGON_ARCHIVE(form, dir, idx, retail_expr) EMI_ArchiveLoad((retail_expr))
  #define HOOK_PERSONAL_ACTION_CALL(table, idx)                     ((table)[(idx)]())

#else

  #include "platform/safe_math.h"

SEAM_HELPER static inline int Hook_AddCappedStatValue(u16* value, s32 delta, s64 stat_limit) {
    s64 limit   = stat_limit < 0 ? 0 : (stat_limit > (s64)U16_MAX ? (s64)U16_MAX : stat_limit);
    s64 current = (s64)*value;
    s64 next;

    if (current >= limit) {
        return 0;
    }
    next = current + (s64)delta;
    if (next > limit) {
        next = limit;
    } else if (next < 0) {
        next = 0;
    }
    *value = (u16)next;
    return 1;
}

SEAM_HELPER static inline s16 Hook_AddStatValue(u16* value, s32 delta, s64 stat_limit) {
    s64 limit   = stat_limit < 0 ? 0 : (stat_limit > (s64)U16_MAX ? (s64)U16_MAX : stat_limit);
    s64 current = (s64)*value;
    s64 next;

    if (current >= limit) {
        return 0;
    }
    next = current + (s64)delta;
    if (next > limit) {
        s64 diff = limit - current;
        *value   = (u16)limit;
        return (diff > (s64)S16_MAX) ? S16_MAX : (s16)diff;
    }
    if (next < 0) {
        next = 0;
    }
    *value = (u16)next;
    return 0;
}

SEAM_HELPER static inline s32 Hook_ClampScaledStat(s32 scaled, s32 stat_limit) {
    s32 limit = ClampS32(stat_limit, 0, S16_MAX);
    return ClampS32(scaled, 0, limit);
}

  #define HOOK_CAP_STAT_ADD(value, delta)                                                                             \
      do {                                                                                                            \
          return Hook_AddCappedStatValue((value), (delta), (s64)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U))); \
      } while (0)

  #define HOOK_ADD_STAT_CAPPED(value, delta)                                                                    \
      do {                                                                                                      \
          return Hook_AddStatValue((value), (delta), (s64)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U))); \
      } while (0)

  #define HOOK_SCALE_STAT_CLAMP(scaled)                                                                      \
      do {                                                                                                   \
          return (s16)Hook_ClampScaledStat((scaled), (s32)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 999))); \
      } while (0)

  #define HOOK_CAN_CHANGE_PARTY_CHECK(retail_cond, area_id)            \
      HOOK_VALUE(HOOK_CAN_CHANGE_PARTY, (retail_cond) != 0, (area_id))

SEAM_HELPER static inline int Hook_ApplyPartyComposeSlot(s32 slot, u8* result_out) {
    if (slot >= 0 && slot < 0x80) {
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

SEAM_HELPER static inline int Hook_IsWyndiaDuoParty(u8 party_size, const u8* order, u8 nina_id, u8 rei_id) {
    if (party_size != 2u || order == NULL) {
        return 0;
    }
    return (order[0] == nina_id && order[1] == rei_id) || (order[0] == rei_id && order[1] == nina_id);
}

/* Recover Wyndia Castle case 22 ONLY on re-entry after flag 0x30 is already set:
 * scroll route 2 and King actor are skipped when flag 0x30 is set, so never skip
 * a first-time entry where flag 0x30 is still clear. */
SEAM_HELPER static inline int Hook_ShouldRecoverWyndiaCase22(int flag30_set, u8 scroll_mode, u8 script_var0,
                                                             u8 leader_mode) {
    (void)leader_mode;
    if (script_var0 != 0u) {
        return 0;
    }
    if (flag30_set != 0 && scroll_mode == 0u) {
        return 1;
    }
    return 0;
}

/* On first-time Wyndia Castle case 22 (flag 0x30 clear), restart the cutscene
 * instead of skipping if Scene_SetupParty(8) failed or scroll route 2 stopped. */
SEAM_HELPER static inline int Hook_ShouldRestartWyndiaCase22Scene(int flag30_set, u8 scroll_mode, u8 script_var0,
                                                                  u8 leader_mode) {
    if (flag30_set != 0 || script_var0 != 0u) {
        return 0;
    }
    return leader_mode != 2u || scroll_mode == 0u;
}

SEAM_HELPER static inline int Hook_IsSoloLeaderArea(u8 request_flags, u16 area_id, int flag_119_set, u16 desert_area_id,
                                                    u16 adult_camp_area_id) {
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
                      int hook_was_empty__   = (hook_member__->header.flags & PARTY_MEMBER_FLAG_OCCUPIED) == 0u;  \
                      u8  hook_roster_slot__ = ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, hook_char_id__, 0u);        \
                      hook_member__->chr     = g_SaveData.characters[hook_roster_slot__];                         \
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
          } else {                                                                                                \
              void*        hook_saved_self__ = SELF(void);                                                        \
              PartyMember* hook_leader__     = &g_Game.members[0];                                                \
              u8           hook_char_id__    = g_SaveData.party.order[PARTY_ORDER_FIELD][0];                      \
              if (hook_char_id__ != CHAR_ID_BLANK) {                                                              \
                  u8 hook_roster_slot__ = ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, hook_char_id__, 0u);             \
                  hook_leader__->chr    = g_SaveData.characters[hook_roster_slot__];                              \
                  Hook_PartyInitFieldHeader(&hook_leader__->header.flags, PARTY_MEMBER_FLAG_OCCUPIED,             \
                                            &hook_leader__->character_index, hook_roster_slot__,                  \
                                            &hook_leader__->chr.character_id, hook_char_id__,                     \
                                            &hook_leader__->status.field.flags.unsigned_value);                   \
                  SELF_SET(hook_leader__);                                                                        \
                  ((Actor*)hook_leader__)->vars[2] = 0;                                                           \
                  Party_MemberLoadSprite(hook_char_id__, 0u);                                                     \
                  Party_SetFieldFlagsByStatus();                                                                  \
                  Script_Select(((Actor*)hook_leader__)->direction);                                              \
                  SELF_SET(hook_saved_self__);                                                                    \
              }                                                                                                   \
          }                                                                                                       \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_OR_RECOVER(scene_id, target_step)                                    \
      Hook_ApplySceneSetupRecovery(Scene_SetupParty((scene_id)), &g_ScriptVars[0], (u8)(target_step))

  #define HOOK_SCENE_ENSURE_WYNDIA_DUO()                                                                           \
      do {                                                                                                         \
          if (!Hook_IsWyndiaDuoParty(g_PartySize, g_PartyFieldOrder, CHAR_ID_NINA_ADULT, CHAR_ID_REI)) {           \
              void* hook_saved_self__ = SELF(void);                                                                \
              u8    hook_snap__[PARTY_SLOT_COUNT];                                                                 \
              s32   hook_i__;                                                                                      \
              int   hook_has_nina__ = 0;                                                                           \
              int   hook_has_rei__  = 0;                                                                           \
              for (hook_i__ = 0; hook_i__ < PARTY_SLOT_COUNT; hook_i__++) {                                        \
                  hook_snap__[hook_i__] = g_PartyFieldOrder[hook_i__];                                             \
              }                                                                                                    \
              for (hook_i__ = 0; hook_i__ < PARTY_SLOT_COUNT; hook_i__++) {                                        \
                  u8 hook_id__ = hook_snap__[hook_i__];                                                            \
                  if (hook_id__ != CHAR_ID_BLANK && hook_id__ != CHAR_ID_NINA_ADULT && hook_id__ != CHAR_ID_REI) { \
                      Party_MemberRemove(hook_id__);                                                               \
                  }                                                                                                \
              }                                                                                                    \
              EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);            \
              Party_BattlersBuild(PARTY_ORDER_FIELD);                                                              \
              for (hook_i__ = 0; hook_i__ < PARTY_SLOT_COUNT; hook_i__++) {                                        \
                  if (g_PartyFieldOrder[hook_i__] == CHAR_ID_NINA_ADULT) {                                         \
                      hook_has_nina__ = 1;                                                                         \
                  } else if (g_PartyFieldOrder[hook_i__] == CHAR_ID_REI) {                                         \
                      hook_has_rei__ = 1;                                                                          \
                  }                                                                                                \
              }                                                                                                    \
              if (!hook_has_nina__) {                                                                              \
                  Party_MemberJoin(CHAR_ID_NINA_ADULT);                                                            \
              }                                                                                                    \
              if (!hook_has_rei__) {                                                                               \
                  Party_MemberJoin(CHAR_ID_REI);                                                                   \
              }                                                                                                    \
              for (hook_i__ = 0; hook_i__ < g_PartySize && hook_i__ < PARTY_SLOT_COUNT; hook_i__++) {              \
                  SELF_SET(&g_Game.members[hook_i__]);                                                             \
                  Party_MemberLoadSprite(g_Game.members[hook_i__].chr.character_id, (u8)hook_i__);                 \
              }                                                                                                    \
              Party_LoadPalettes();                                                                                \
              SELF_SET(hook_saved_self__);                                                                         \
          }                                                                                                        \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE20_PREPARE()           \
      do {                                             \
          if (SYS_TestFlag(g_SceneFlags, 0x30) == 0) { \
              HOOK_SCENE_ENSURE_WYNDIA_DUO();          \
          }                                            \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE40_PREPARE()           \
      do {                                             \
          if (SYS_TestFlag(g_SceneFlags, 0x31) == 0) { \
              HOOK_SCENE_ENSURE_WYNDIA_DUO();          \
          }                                            \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE50_PREPARE()           \
      do {                                             \
          if (SYS_TestFlag(g_SceneFlags, 0x33) == 0) { \
              HOOK_SCENE_ENSURE_WYNDIA_DUO();          \
          }                                            \
      } while (0)

  #define HOOK_SCENE_ANGEL_TOWER_SETUP(next_stmt) \
      do {                                        \
          g_ScriptVars[0] = 0x20;                 \
          if (Scene_SetupParty(2) != 0) {         \
              g_ScriptVars[0]          = 0;       \
              g_ScenarioState.sub_step = 14;      \
          } else {                                \
              next_stmt;                          \
          }                                       \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE120_SETUP(next_stmt)                                                 \
      do {                                                                                           \
          if (Scene_SetupParty(2) != 0) {                                                            \
              SYS_SetFlag(g_SceneFlags, 0x39);                                                       \
              SYS_SetFlag(g_SceneFlags, 0x40);                                                       \
              g_GameFlags ^= 0x80;                                                                   \
              SYS_SetFlag(g_SceneFlags, 0x3A);                                                       \
              Game_ClearScriptActive();                                                              \
              SCENARIO_RETURN_TO_START();                                                            \
              Game_RequestAreaChange(AREA_ID_DURANDAL, TO_COORD(26), TO_COORD(28), FACING_UP_RIGHT); \
          } else {                                                                                   \
              next_stmt;                                                                             \
          }                                                                                          \
      } while (0)

  #define HOOK_SCENE_CASTLE_TALK_SETUP()  \
      do {                                \
          if (Scene_SetupParty(1) != 0) { \
              Game_ClearScriptActive();   \
          }                               \
      } while (0)

  #define HOOK_GAME_ENTER_AREA_SETUP_PARTY(scene_id)                                                           \
      do {                                                                                                     \
          if (Scene_SetupParty((scene_id)) != 0 && g_Game.members[0].pos.x.fixed == 0 &&                       \
              g_Game.members[0].pos.y.fixed == 0) {                                                            \
              Game_SpawnParty(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed, FACING_UP_LEFT); \
          }                                                                                                    \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASTLE_ENTRY(area_id, x, y, facing)            \
      do {                                                                 \
          if (SYS_TestFlag(g_SceneFlags, 0x30) != 0) {                     \
              Game_ClearScriptActive();                                    \
              SCENARIO_RETURN_TO_START();                                  \
              Game_RequestAreaChange((area_id), (x), (y), FACING_UP_LEFT); \
          } else {                                                         \
              HOOK_SCENE_ENSURE_WYNDIA_DUO();                              \
              Game_RequestAreaChange((area_id), (x), (y), (facing));       \
          }                                                                \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE22_RELEASE()                                              \
      do {                                                                                \
          void* hook_saved_self__ = SELF(void);                                           \
          s32   hook_slot__;                                                              \
          if (g_Game.members[0].pos.x.fixed == 0 && g_Game.members[0].pos.y.fixed == 0) { \
              g_Game.members[0].pos.x.fixed = g_AreaScrollTargetCoordX.fixed;             \
              g_Game.members[0].pos.y.fixed = g_AreaScrollTargetCoordY.fixed;             \
              g_Game.members[0].facing      = FACING_UP_LEFT;                             \
          }                                                                               \
          for (hook_slot__ = 0; hook_slot__ < PARTY_SLOT_COUNT; hook_slot__++) {          \
              PartyMember* hook_member__ = &g_Game.members[hook_slot__];                  \
              if (hook_member__->header.mode == 2u) {                                     \
                  Hook_ReleaseScriptedPartyMember(&hook_member__->header.mode);           \
                  hook_member__->header.step            = 0u;                             \
                  ((Actor*)hook_member__)->vars[0]      = 0;                              \
                  ((Actor*)hook_member__)->vars[1]      = 0;                              \
                  ((Actor*)hook_member__)->vars[3]      = 0;                              \
                  ((Actor*)hook_member__)->option_flags = 0;                              \
                  hook_member__->status.field.flags.unsigned_value &= (u8)~0x04u;         \
                  SELF_SET(hook_member__);                                                \
                  Script_Request(((Actor*)hook_member__)->direction);                     \
              }                                                                           \
          }                                                                               \
          SELF_SET(hook_saved_self__);                                                    \
          g_AreaScrollMode = 0u;                                                          \
          g_ScriptVars[0]  = 0xFu;                                                        \
      } while (0)

  #define HOOK_SCENE_WYNDIA_CASE22_RECOVER()                                                                   \
      do {                                                                                                     \
          if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE && g_GameRequest == GAME_REQUEST_IDLE) {                   \
              int hook_flag30__ = SYS_TestFlag(g_SceneFlags, 0x30) != 0;                                       \
              if (Hook_ShouldRecoverWyndiaCase22(hook_flag30__, g_AreaScrollMode, g_ScriptVars[0],             \
                                                 g_Game.members[0].header.mode)) {                             \
                  HOOK_SCENE_WYNDIA_CASE22_RELEASE();                                                          \
              } else if (Hook_ShouldRestartWyndiaCase22Scene(hook_flag30__, g_AreaScrollMode, g_ScriptVars[0], \
                                                             g_Game.members[0].header.mode)) {                 \
                  HOOK_SCENE_ENSURE_WYNDIA_DUO();                                                              \
                  if (g_AreaScrollMode == 0u) {                                                                \
                      Area_ScrollStartRoute(2);                                                                \
                  }                                                                                            \
                  if (g_Game.members[0].header.mode != 2u) {                                                   \
                      if (Scene_SetupParty(8) == 0) {                                                          \
                          g_AreaWalkFlags &= ~AREA_WALK_ACCEPT_LOCK;                                           \
                      } else {                                                                                 \
                          HOOK_SCENE_WYNDIA_CASE22_RELEASE();                                                  \
                      }                                                                                        \
                  }                                                                                            \
              }                                                                                                \
          }                                                                                                    \
      } while (0)

  #define HOOK_PARTY_ARCHIVE_MEMBER_PTR(idx, retail_expr)                                                  \
      (((u32)(idx) < (u32)ARRAY_COUNT(g_PartyArchiveMembers)) ? (retail_expr)                              \
                                                              : g_SaveData.party.order[PARTY_ORDER_FIELD])

  #define HOOK_PARTY_ARCHIVE_MEMBER_ID(idx, slot, retail_expr)                                        \
      (((u32)(idx) < (u32)ARRAY_COUNT(g_PartyArchiveMembers))                                         \
           ? (retail_expr)                                                                            \
           : g_SaveData.party.order[PARTY_ORDER_FIELD][SafeIndex((u32)(slot), PARTY_SLOT_COUNT, 0u)])

  #define HOOK_EMI_LOAD_DRAGON_ARCHIVE(form, dir, idx, retail_expr)                         \
      do {                                                                                  \
          u32 hook_df__    = (u32)(form);                                                   \
          u32 hook_dir__   = (u32)(dir);                                                    \
          u32 hook_index__ = (u32)(idx);                                                    \
          if (hook_df__ < (u32)ARRAY_COUNT(g_BattleDragonArchives) && hook_dir__ < 2u &&    \
              g_BattleDragonArchives[hook_df__][hook_dir__] != NULL &&                      \
              hook_index__ < (u32)ARRAY_COUNT(g_PartyArchiveMembers)) {                     \
              EMI_ArchiveLoad(g_BattleDragonArchives[hook_df__][hook_dir__][hook_index__]); \
          }                                                                                 \
      } while (0)

  #define HOOK_PERSONAL_ACTION_CALL(table, idx)                 \
      do {                                                      \
          u32 hook_pa_index__ = (u32)(idx);                     \
          if (hook_pa_index__ < (u32)ARRAY_COUNT(table)) {      \
              (table)[hook_pa_index__]();                       \
          } else {                                              \
              g_Game.current->u.field.mode.unsigned_value = 0u; \
          }                                                     \
      } while (0)

#endif

#endif /* HOOKS_MODS_PARTY_H */
