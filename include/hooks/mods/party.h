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
  #define HOOK_SCENE_SETUP_PARTY_OR_CLEAR(scene_id)                      Scene_SetupParty((scene_id))
  #define HOOK_SCENE_SETUP_PARTY_AND_SET_VAR0(scene_id, var0_val) \
      Scene_SetupParty((scene_id));                               \
      g_ScriptVars[0] = (var0_val)
  #define HOOK_SCENE_SETUP_PARTY_OR_SET_VAR(scene_id, target, val) Scene_SetupParty((scene_id))
  #define HOOK_SCENE_SETUP_PARTY_OR_JUMP(scene_id, var0_val, step_val, sub_val) \
      Scene_SetupParty((scene_id));                                             \
      g_ScenarioState.step     = (step_val);                                    \
      g_ScenarioState.sub_step = 0
  #define HOOK_SCENE_SETUP_PARTY_FALLBACK_VAR0(res, val) ((void)0)
  #define HOOK_SCENE_STASH_PARTY_EXCEPT_RYU_ADULT()                                    \
      for (slot = 0; slot < g_PartySize; slot++) {                                     \
          ids[slot] = g_StashedPartyIds[slot] = g_Game.members[slot].chr.character_id; \
      }                                                                                \
      for (slot = 0; slot < 3; slot++) {                                               \
          if (ids[slot] != CHAR_ID_RYU_ADULT) {                                        \
              Party_MemberRemove(ids[slot]);                                           \
          }                                                                            \
      }
  #define HOOK_PARTY_REMOVE_COMPANIONS_BODY()                                                  \
      Party_MemberRemove(CHAR_ID_GARR);                                                        \
      g_SaveData.characters[g_CharSlot[CHAR_ID_NINA_YOUNG]].party_flags &= ~PARTY_FLAG_JOINED; \
      g_SaveData.characters[g_CharSlot[CHAR_ID_MOMO]].party_flags &= ~PARTY_FLAG_JOINED;       \
      g_SaveData.characters[g_CharSlot[CHAR_ID_PECO]].party_flags &= ~PARTY_FLAG_JOINED;       \
      g_SaveData.characters[g_CharSlot[CHAR_ID_GARR]].party_flags &= ~PARTY_FLAG_JOINED
  #define HOOK_SCENE_START_ACTOR(actor, scene, step) \
      Scene_SetupParty(scene);                       \
      (actor)->header.mode   = 4;                    \
      (actor)->move_mode     = 2;                    \
      (actor)->script_index  = (step);               \
      (actor)->script_cursor = 0
  #define HOOK_SCENE_WYNDIA_CASE20_PREPARE()                    ((void)0)
  #define HOOK_SCENE_WYNDIA_CASE40_PREPARE()                    ((void)0)
  #define HOOK_SCENE_WYNDIA_CASE50_PREPARE()                    ((void)0)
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

PORT_HELPER static inline int Hook_AddCappedStatValue(u16* value, s32 delta, s64 stat_limit) {
    s64 limit = stat_limit < 0 ? 0 : (stat_limit > (s64)U16_MAX ? (s64)U16_MAX : stat_limit);
    s64 current;
    s64 next;

    if (value == NULL) {
        return 0;
    }
    current = (s64)*value;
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

PORT_HELPER static inline s16 Hook_AddStatValue(u16* value, s32 delta, s64 stat_limit) {
    s64 limit = stat_limit < 0 ? 0 : (stat_limit > (s64)U16_MAX ? (s64)U16_MAX : stat_limit);
    s64 current;
    s64 next;

    if (value == NULL) {
        return 0;
    }
    current = (s64)*value;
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

PORT_HELPER static inline s32 Hook_ClampScaledStat(s32 scaled, s32 stat_limit) {
    s32 limit = ClampS32(stat_limit, 0, S16_MAX);
    return ClampS32(scaled, 0, limit);
}

  #define HOOK_CAP_STAT_ADD(value, delta)                                                                        \
      return Hook_AddCappedStatValue((value), (delta), (s64)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U)))

  #define HOOK_ADD_STAT_CAPPED(value, delta)                                                               \
      return Hook_AddStatValue((value), (delta), (s64)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 0x3E7U)))

  #define HOOK_SCALE_STAT_CLAMP(scaled)                                                                 \
      return (s16)Hook_ClampScaledStat((scaled), (s32)HOOK_VALUE(HOOK_LIMIT_STAT, HOOK_CAP(stat, 999)))

  #define HOOK_CAN_CHANGE_PARTY_CHECK(retail_cond, area_id)            \
      HOOK_VALUE(HOOK_CAN_CHANGE_PARTY, (retail_cond) != 0, (area_id))

PORT_HELPER static inline int Hook_ApplyPartyComposeSlot(s32 slot, u8* result_out) {
    if (result_out != NULL && slot >= 0 && slot < 0x80) {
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

PORT_HELPER static inline void Hook_PartyClearTrailingFields(u8* flags, u8* mode, u8* step, u8* char_index, u8* char_id,
                                                             u8 blank_id) {
    if (flags == NULL || mode == NULL || step == NULL || char_index == NULL || char_id == NULL) {
        return;
    }
    *flags      = 0;
    *mode       = 0;
    *step       = 0;
    *char_index = 0;
    *char_id    = blank_id;
}

/* Scene_SetupParty returns 0 on success and 1 on party mismatch failure. */
PORT_HELPER static inline void Hook_ApplySceneSetupRecovery(s32 setup_result, u8* script_state_out, u8 target_step) {
    if (setup_result != 0 && script_state_out != NULL) {
        *script_state_out = target_step;
    }
}

PORT_HELPER static inline int Hook_IsWyndiaDuoParty(u8 party_size, const u8* order, u8 nina_id, u8 rei_id) {
    if (party_size != 2u || order == NULL) {
        return 0;
    }
    return (order[0] == nina_id && order[1] == rei_id) || (order[0] == rei_id && order[1] == nina_id);
}

/* Recover Wyndia Castle case 22 ONLY on re-entry after flag 0x30 is already set:
 * scroll route 2 and King actor are skipped when flag 0x30 is set, so never skip
 * a first-time entry where flag 0x30 is still clear. */
PORT_HELPER static inline int Hook_ShouldRecoverWyndiaCase22(int flag30_set, u8 scroll_mode, u8 script_var0,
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
 * ONLY when neither the scripted leader nor camera scroll is running (both idle).
 * Never re-trigger scroll route 2 while leader_mode == 2u (Nina kneeling / talking). */
PORT_HELPER static inline int Hook_ShouldRestartWyndiaCase22Scene(int flag30_set, u8 scroll_mode, u8 script_var0,
                                                                  u8 leader_mode) {
    if (flag30_set != 0 || script_var0 != 0u) {
        return 0;
    }
    return leader_mode != 2u && scroll_mode == 0u;
}

PORT_HELPER static inline int Hook_IsSoloLeaderArea(u8 request_flags, u16 area_id, int flag_119_set, u16 desert_area_id,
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

PORT_HELPER static inline void Hook_ReleaseScriptedPartyMember(u8* header_mode) {
    if (header_mode != NULL && *header_mode == 2u) {
        *header_mode = 1u;
    }
}

PORT_HELPER static inline void Hook_PartyInitFieldHeader(u8* flags, u8 occupied_flag, u8* char_index, u8 roster_slot,
                                                         u8* char_id_out, u8 char_id, u8* field_flags) {
    if (flags == NULL || char_index == NULL || char_id_out == NULL || field_flags == NULL) {
        return;
    }
    *flags       = occupied_flag;
    *char_index  = roster_slot;
    *char_id_out = char_id;
    *field_flags &= 0xFEu;
}

PORT_HELPER static inline void Hook_PartyCopySlotIfEmpty(int was_empty, s32 slot, void* member_pos,
                                                         const void* leader_pos, u32 pos_size, u8* member_facing,
                                                         u8 leader_facing, u8* member_layer, u8 leader_layer,
                                                         u8* scale_flag, s32* scale_x, s32* scale_y, s32 scale_one,
                                                         u8* mode, u8* step) {
    if (was_empty && slot > 0 && member_pos != NULL && leader_pos != NULL && member_facing != NULL &&
        member_layer != NULL && scale_flag != NULL && scale_x != NULL && scale_y != NULL && mode != NULL &&
        step != NULL) {
        u32       i;
        u8*       dst = (u8*)member_pos;
        const u8* src = (const u8*)leader_pos;
        for (i = 0u; i < pos_size; i++) {
            dst[i] = src[i];
        }
        *member_facing = leader_facing;
        *member_layer  = leader_layer;
        *scale_flag    = 0u;
        *scale_x       = scale_one;
        *scale_y       = scale_one;
        *mode          = 0u;
        *step          = 0u;
    }
}

PORT_HELPER static inline void Hook_PartyFinalizeMemberLoad(u8* var2, s32 slot, u8 char_id, u8 direction,
                                                            void (*load_sprite)(s32, s32), void (*set_flags)(void),
                                                            void (*select_script)(u8)) {
    if (var2 != NULL) {
        *var2 = (u8)slot;
    }
    if (load_sprite != NULL) {
        load_sprite((s32)char_id, slot);
    }
    if (set_flags != NULL) {
        set_flags();
    }
    if (select_script != NULL) {
        select_script(direction);
    }
}

  #define HOOK_PARTY_REBUILD_FIELD_ACTORS()                                                                         \
      do {                                                                                                          \
          void* hook_saved_self__ = SELF(void);                                                                     \
          s32   hook_slot__;                                                                                        \
          int   hook_solo__  = Hook_IsSoloLeaderArea(LOBU(g_GameRequestFlags), LOHU(g_GameAreaId),                  \
                                                     SYS_TestFlag(g_SaveData.scene_event_flags, 119u) != 0,         \
                                                     AREA_ID_DESERT_OF_DEATH_MAP, AREA_ID_ADULT_CAMP);              \
          s32   hook_count__ = hook_solo__ ? 1 : PARTY_SLOT_COUNT;                                                  \
          if (!hook_solo__) {                                                                                       \
              g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);                                                    \
          }                                                                                                         \
          for (hook_slot__ = 0; hook_slot__ < hook_count__; hook_slot__++) {                                        \
              PartyMember* hook_member__  = &g_Game.members[hook_slot__];                                           \
              u8           hook_char_id__ = (hook_solo__ || hook_slot__ < g_Game.party_size)                        \
                                                ? g_SaveData.party.order[PARTY_ORDER_FIELD][hook_slot__]            \
                                                : CHAR_ID_BLANK;                                                    \
              if (hook_char_id__ != CHAR_ID_BLANK) {                                                                \
                  int hook_was_empty__   = (hook_member__->header.flags & PARTY_MEMBER_FLAG_OCCUPIED) == 0u;        \
                  u8  hook_roster_slot__ = ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, hook_char_id__, 0u);              \
                  hook_member__->chr     = g_SaveData.characters[hook_roster_slot__];                               \
                  Hook_PartyInitFieldHeader(&hook_member__->header.flags, PARTY_MEMBER_FLAG_OCCUPIED,               \
                                            &hook_member__->character_index, hook_roster_slot__,                    \
                                            &hook_member__->chr.character_id, hook_char_id__,                       \
                                            &hook_member__->status.field.flags.unsigned_value);                     \
                  if (!hook_solo__) {                                                                               \
                      Hook_PartyCopySlotIfEmpty(                                                                    \
                          hook_was_empty__, hook_slot__, &hook_member__->pos, &g_Game.members[0].pos,               \
                          (u32)sizeof(hook_member__->pos), &hook_member__->facing, g_Game.members[0].facing,        \
                          &hook_member__->draw_layer, g_Game.members[0].draw_layer, &hook_member__->scale_flag,     \
                          &hook_member__->scale.x, &hook_member__->scale.y, COORD_ONE, &hook_member__->header.mode, \
                          &hook_member__->header.step);                                                             \
                  }                                                                                                 \
                  SELF_SET(hook_member__);                                                                          \
                  Hook_PartyFinalizeMemberLoad(&((Actor*)hook_member__)->vars[2], hook_slot__, hook_char_id__,      \
                                               ((Actor*)hook_member__)->direction, Party_MemberLoadSprite,          \
                                               Party_SetFieldFlagsByStatus, Script_Select);                         \
              } else if (!hook_solo__) {                                                                            \
                  Hook_PartyClearTrailingFields(&hook_member__->header.flags, &hook_member__->header.mode,          \
                                                &hook_member__->header.step, &hook_member__->character_index,       \
                                                &hook_member__->chr.character_id, CHAR_ID_BLANK);                   \
              }                                                                                                     \
          }                                                                                                         \
          SELF_SET(hook_saved_self__);                                                                              \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_OR_RECOVER(scene_id, target_step)                                    \
      Hook_ApplySceneSetupRecovery(Scene_SetupParty((scene_id)), &g_ScriptVars[0], (u8)(target_step))

  #define HOOK_SCENE_SETUP_PARTY_OR_CLEAR(scene_id) \
      do {                                          \
          if (Scene_SetupParty((scene_id)) != 0) {  \
              Game_ClearScriptActive();             \
          }                                         \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_AND_SET_VAR0(scene_id, var0_val) \
      do {                                                        \
          if (Scene_SetupParty((scene_id)) == 0) {                \
              g_ScriptVars[0] = (var0_val);                       \
          } else {                                                \
              g_ScriptVars[0] = 0;                                \
              Game_ClearScriptActive();                           \
          }                                                       \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_OR_SET_VAR(scene_id, target, val) \
      do {                                                         \
          if (Scene_SetupParty((scene_id)) != 0) {                 \
              (target) = (val);                                    \
          }                                                        \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_OR_JUMP(scene_id, var0_val, step_val, sub_val) \
      do {                                                                      \
          if (Scene_SetupParty((scene_id)) != 0) {                              \
              g_ScriptVars[0]          = (var0_val);                            \
              g_ScenarioState.step     = (step_val);                            \
              g_ScenarioState.sub_step = (sub_val);                             \
          } else {                                                              \
              g_ScenarioState.step     = (step_val);                            \
              g_ScenarioState.sub_step = 0;                                     \
          }                                                                     \
      } while (0)

  #define HOOK_SCENE_SETUP_PARTY_FALLBACK_VAR0(res, val) \
      do {                                               \
          if ((u8)(res) != 0) {                          \
              g_ScriptVars[0] = (val);                   \
          }                                              \
      } while (0)

  #define HOOK_SCENE_STASH_PARTY_EXCEPT_RYU_ADULT()                                        \
      do {                                                                                 \
          for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {                                \
              ids[slot] = CHAR_ID_BLANK;                                                   \
          }                                                                                \
          for (slot = 0; slot < g_PartySize; slot++) {                                     \
              ids[slot] = g_StashedPartyIds[slot] = g_Game.members[slot].chr.character_id; \
          }                                                                                \
          for (; slot < 3; slot++) {                                                       \
              g_StashedPartyIds[slot] = CHAR_ID_BLANK;                                     \
          }                                                                                \
          for (slot = 0; slot < 3; slot++) {                                               \
              if (ids[slot] != CHAR_ID_BLANK && ids[slot] != CHAR_ID_RYU_ADULT) {          \
                  Party_MemberRemove(ids[slot]);                                           \
              }                                                                            \
          }                                                                                \
      } while (0)

  #define HOOK_PARTY_REMOVE_COMPANIONS_BODY()                                                               \
      do {                                                                                                  \
          u8 port_order__[PARTY_SLOT_COUNT];                                                                \
          u8 port_i__;                                                                                      \
          for (port_i__ = 0; port_i__ < PARTY_SLOT_COUNT; port_i__++) {                                     \
              port_order__[port_i__] = g_PartyFieldOrder[port_i__];                                         \
          }                                                                                                 \
          for (port_i__ = 0; port_i__ < PARTY_SLOT_COUNT; port_i__++) {                                     \
              if (port_order__[port_i__] != CHAR_ID_BLANK && port_order__[port_i__] != CHAR_ID_RYU_YOUNG) { \
                  Party_MemberRemove(port_order__[port_i__]);                                               \
              }                                                                                             \
          }                                                                                                 \
          g_SaveData.characters[g_CharSlot[CHAR_ID_NINA_YOUNG]].party_flags &= ~PARTY_FLAG_JOINED;          \
          g_SaveData.characters[g_CharSlot[CHAR_ID_MOMO]].party_flags &= ~PARTY_FLAG_JOINED;                \
          g_SaveData.characters[g_CharSlot[CHAR_ID_PECO]].party_flags &= ~PARTY_FLAG_JOINED;                \
          g_SaveData.characters[g_CharSlot[CHAR_ID_GARR]].party_flags &= ~PARTY_FLAG_JOINED;                \
          g_SaveData.characters[g_CharSlot[CHAR_ID_REI]].party_flags &= ~PARTY_FLAG_JOINED;                 \
          g_SaveData.characters[g_CharSlot[CHAR_ID_NINA_ADULT]].party_flags &= ~PARTY_FLAG_JOINED;          \
          g_SaveData.characters[g_CharSlot[CHAR_ID_RYU_ADULT]].party_flags &= ~PARTY_FLAG_JOINED;           \
      } while (0)

  #define HOOK_SCENE_START_ACTOR(actor, scene, step) \
      do {                                           \
          if (Scene_SetupParty((scene)) == 0) {      \
              (actor)->header.mode   = 4;            \
              (actor)->move_mode     = 2;            \
              (actor)->script_index  = (step);       \
              (actor)->script_cursor = 0;            \
          } else {                                   \
              Game_ClearScriptActive();              \
          }                                          \
      } while (0)

PORT_HELPER static inline void Hook_CheckWyndiaDuoMembers(const u8* order, u32 slot_count, u8 nina_id, u8 rei_id,
                                                          int* has_nina, int* has_rei) {
    u32 i;

    *has_nina = 0;
    *has_rei  = 0;
    for (i = 0u; i < slot_count; i++) {
        if (order[i] == nina_id) {
            *has_nina = 1;
        } else if (order[i] == rei_id) {
            *has_rei = 1;
        }
    }
}

enum {
    HOOK_WYNDIA_DUO_SLOTS = 3
};

PORT_HELPER static inline void
Hook_EnsureWyndiaDuoMembers(u8* party_size, const u8* order, u32 slot_count, u8 blank_id, u8 ryu_id, u8 nina_id,
                            u8 rei_id, u8 family_pl, void (*remove_member)(s32), void (*load_archives)(u8, u8, u8, u8),
                            void (*build_battlers)(u32), s32 (*join_member)(s32), u32 order_mode) {
    u8  snap[HOOK_WYNDIA_DUO_SLOTS];
    u32 i;
    u32 copy_count = slot_count < (u32)HOOK_WYNDIA_DUO_SLOTS ? slot_count : (u32)HOOK_WYNDIA_DUO_SLOTS;
    int has_nina   = 0;
    int has_rei    = 0;

    if (order == NULL || party_size == NULL) {
        return;
    }
    for (i = 0u; i < copy_count; i++) {
        snap[i] = order[i];
    }
    for (i = 0u; i < copy_count; i++) {
        u8 id = snap[i];
        if (id != blank_id && id != nina_id && id != rei_id && remove_member != NULL) {
            remove_member((s32)id);
        }
    }
    if (load_archives != NULL) {
        load_archives(ryu_id, rei_id, nina_id, family_pl);
    }
    if (build_battlers != NULL) {
        build_battlers(order_mode);
    }
    Hook_CheckWyndiaDuoMembers(order, copy_count, nina_id, rei_id, &has_nina, &has_rei);
    if (!has_nina && join_member != NULL) {
        (void)join_member((s32)nina_id);
    }
    if (!has_rei && join_member != NULL) {
        (void)join_member((s32)rei_id);
    }
    (void)party_size;
}

  #define HOOK_SCENE_ENSURE_WYNDIA_DUO()                                                                     \
      do {                                                                                                   \
          if (!Hook_IsWyndiaDuoParty(g_PartySize, g_PartyFieldOrder, CHAR_ID_NINA_ADULT, CHAR_ID_REI)) {     \
              void* hook_saved_self__ = SELF(void);                                                          \
              s32   hook_i__;                                                                                \
              Hook_EnsureWyndiaDuoMembers(&g_PartySize, g_PartyFieldOrder, PARTY_SLOT_COUNT, CHAR_ID_BLANK,  \
                                          CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_REI, EMI_FAMILY_PL, \
                                          Party_MemberRemove, EMI_PartyLoadArchives, Party_BattlersBuild,    \
                                          Party_MemberJoin, PARTY_ORDER_FIELD);                              \
              for (hook_i__ = 0; hook_i__ < g_PartySize && hook_i__ < PARTY_SLOT_COUNT; hook_i__++) {        \
                  SELF_SET(&g_Game.members[hook_i__]);                                                       \
                  Party_MemberLoadSprite(g_Game.members[hook_i__].chr.character_id, (u8)hook_i__);           \
              }                                                                                              \
              Party_LoadPalettes();                                                                          \
              SELF_SET(hook_saved_self__);                                                                   \
          }                                                                                                  \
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

PORT_HELPER static inline int Hook_RunAngelTowerSetup(u8* var0, u8* sub_step, s32 setup_result) {
    if (var0 == NULL || sub_step == NULL) {
        return 0;
    }
    *var0 = 0x20u;
    if (setup_result != 0) {
        *var0     = 0u;
        *sub_step = 14u;
        return 0;
    }
    return 1;
}

  #define HOOK_SCENE_ANGEL_TOWER_SETUP(next_stmt)                                                    \
      if (Hook_RunAngelTowerSetup(&g_ScriptVars[0], &g_ScenarioState.sub_step, Scene_SetupParty(2))) \
      next_stmt

PORT_HELPER static inline int Hook_RunWyndiaCase120Setup(s32 setup_result, void* flags, u16* game_flags,
                                                         void (*set_flag)(void*, u32), void (*clear_script)(void)) {
    if (setup_result != 0) {
        if (set_flag == NULL || game_flags == NULL || clear_script == NULL) {
            return 0;
        }
        set_flag(flags, 0x39u);
        set_flag(flags, 0x40u);
        *game_flags ^= 0x80u;
        set_flag(flags, 0x3Au);
        clear_script();
        return 0;
    }
    return 1;
}

  #define HOOK_SCENE_WYNDIA_CASE120_SETUP(next_stmt)                                                    \
      do {                                                                                              \
          if (!Hook_RunWyndiaCase120Setup(Scene_SetupParty(2), g_SceneFlags, &g_GameFlags, SYS_SetFlag, \
                                          Game_ClearScriptActive)) {                                    \
              SCENARIO_RETURN_TO_START();                                                               \
              Game_RequestAreaChange(AREA_ID_DURANDAL, TO_COORD(26), TO_COORD(28), FACING_UP_RIGHT);    \
          } else {                                                                                      \
              next_stmt;                                                                                \
          }                                                                                             \
      } while (0)

  #define HOOK_SCENE_CASTLE_TALK_SETUP() \
      if (Scene_SetupParty(1) != 0)      \
      Game_ClearScriptActive()

PORT_HELPER static inline int Hook_ShouldRespawnAfterSetupFail(s32 setup_result, s32 pos_x, s32 pos_y) {
    return setup_result != 0 && pos_x == 0 && pos_y == 0;
}

  #define HOOK_GAME_ENTER_AREA_SETUP_PARTY(scene_id)                                                           \
      do {                                                                                                     \
          s32 hook_setup_rc__ = Scene_SetupParty((scene_id));                                                  \
          if (Hook_ShouldRespawnAfterSetupFail(hook_setup_rc__, g_Game.members[0].pos.x.fixed,                 \
                                               g_Game.members[0].pos.y.fixed)) {                               \
              Game_SpawnParty(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed, FACING_UP_LEFT); \
          }                                                                                                    \
          if (hook_setup_rc__ != 0 && g_ScenarioState.step == 0) {                                             \
              Game_ClearScriptActive();                                                                        \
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

PORT_HELPER static inline void Hook_ReleasePartyActorFields(u8* mode, u8* step, u8* var0, u8* var1, u8* var3,
                                                            u8* option_flags, u8* field_flags) {
    if (step == NULL || var0 == NULL || var1 == NULL || var3 == NULL || option_flags == NULL || field_flags == NULL) {
        Hook_ReleaseScriptedPartyMember(mode);
        return;
    }
    Hook_ReleaseScriptedPartyMember(mode);
    *step         = 0u;
    *var0         = 0u;
    *var1         = 0u;
    *var3         = 0u;
    *option_flags = 0u;
    *field_flags &= (u8)~0x04u;
}

PORT_HELPER static inline int Hook_ReleaseScriptedPartyMemberFields(u8* mode, u8* step, u8* var0, u8* var1, u8* var3,
                                                                    u8* option_flags, u8* field_flags) {
    if (mode == NULL || *mode != 2u) {
        return 0;
    }
    Hook_ReleasePartyActorFields(mode, step, var0, var1, var3, option_flags, field_flags);
    return 1;
}

PORT_HELPER static inline void Hook_FixWyndiaCase22EntryPosition(s32* x, s32* y, u8* facing, s32 target_x, s32 target_y,
                                                                 u8 target_facing) {
    if (x == NULL || y == NULL || facing == NULL) {
        return;
    }
    if (*x == 0 && *y == 0) {
        *x      = target_x;
        *y      = target_y;
        *facing = target_facing;
    }
}

  #define HOOK_SCENE_WYNDIA_CASE22_RELEASE()                                                                        \
      do {                                                                                                          \
          void* hook_saved_self__ = SELF(void);                                                                     \
          s32   hook_slot__;                                                                                        \
          Hook_FixWyndiaCase22EntryPosition(&g_Game.members[0].pos.x.fixed, &g_Game.members[0].pos.y.fixed,         \
                                            &g_Game.members[0].facing, g_AreaScrollTargetCoordX.fixed,              \
                                            g_AreaScrollTargetCoordY.fixed, FACING_UP_LEFT);                        \
          for (hook_slot__ = 0; hook_slot__ < PARTY_SLOT_COUNT; hook_slot__++) {                                    \
              PartyMember* hook_member__ = &g_Game.members[hook_slot__];                                            \
              if (Hook_ReleaseScriptedPartyMemberFields(                                                            \
                      &hook_member__->header.mode, &hook_member__->header.step, &((Actor*)hook_member__)->vars[0],  \
                      &((Actor*)hook_member__)->vars[1], &((Actor*)hook_member__)->vars[3],                         \
                      &((Actor*)hook_member__)->option_flags, &hook_member__->status.field.flags.unsigned_value)) { \
                  SELF_SET(hook_member__);                                                                          \
                  (void)Script_Request(((Actor*)hook_member__)->direction);                                         \
              }                                                                                                     \
          }                                                                                                         \
          SELF_SET(hook_saved_self__);                                                                              \
          g_AreaScrollMode = 0u;                                                                                    \
          g_ScriptVars[0]  = 0xFu;                                                                                  \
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

PORT_HELPER static inline int Hook_IsDragonArchiveValid(u32 form, u32 dir, u32 idx, u32 form_count, int row_non_null,
                                                        u32 row_length) {
    return form < form_count && dir < 2u && row_non_null != 0 && idx < row_length;
}

  #define HOOK_DRAGON_ARCHIVE_ROW_LENGTH(form)                                                                   \
      ((((u32)(form) == 3u || (u32)(form) == (u32)DRAGON_FORM_TIAMAT || (u32)(form) == (u32)DRAGON_FORM_MAMMOTH) \
            ? (u32)DRAGON_ARCHIVE_SOLO_COUNT                                                                     \
            : (u32)ARRAY_COUNT(g_PartyArchiveMembers)))

  #define HOOK_EMI_LOAD_DRAGON_ARCHIVE(form, dir, idx, retail_expr)                                                \
      if (Hook_IsDragonArchiveValid((u32)(form), (u32)(dir), (u32)(idx), (u32)ARRAY_COUNT(g_BattleDragonArchives), \
                                    ((u32)(form) < (u32)ARRAY_COUNT(g_BattleDragonArchives) && (u32)(dir) < 2u &&  \
                                     g_BattleDragonArchives[(u32)(form)][(u32)(dir)] != NULL),                     \
                                    HOOK_DRAGON_ARCHIVE_ROW_LENGTH(form)))                                         \
      EMI_ArchiveLoad(g_BattleDragonArchives[(u32)(form)][(u32)(dir)][(u32)(idx)])

PORT_HELPER static inline void Hook_PersonalActionCall(const void* actions, u32 count, u32 idx, u8* mode_out) {
    typedef void (*PersonalActionCallback)(void);
    const PersonalActionCallback* table = (const PersonalActionCallback*)actions;

    if (idx < count && table != NULL && table[idx] != NULL) {
        table[idx]();
    } else if (mode_out != NULL) {
        *mode_out = 0u;
    }
}

  #define HOOK_PERSONAL_ACTION_CALL(table, idx)                                          \
      Hook_PersonalActionCall((const void*)(table), (u32)ARRAY_COUNT(table), (u32)(idx), \
                              &g_Game.current->u.field.mode.unsigned_value)

#endif

#endif /* HOOKS_MODS_PARTY_H */
