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

  #define HOOK_PARTY_COMPOSE_FALLBACK(a, b, c, result_out, missing_call)                    \
      do {                                                                                  \
          s32 hook_slot__ = (s32)HOOK_VALUE(HOOK_PARTY_COMPOSE_ARCHIVE, -1, (a), (b), (c)); \
          if (hook_slot__ >= 0 && hook_slot__ < 0xFF) {                                     \
              (result_out) = (u8)hook_slot__;                                               \
          } else {                                                                          \
              missing_call;                                                                 \
          }                                                                                 \
      } while (0)

  #define HOOK_PARTY_REBUILD_FIELD_ACTORS()                                                                         \
      do {                                                                                                          \
          void* hook_saved_self__ = SELF(void);                                                                     \
          s32   hook_slot__;                                                                                        \
          g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);                                                        \
          for (hook_slot__ = 0; hook_slot__ < g_Game.party_size && hook_slot__ < PARTY_SLOT_COUNT; hook_slot__++) { \
              u8           hook_char_id__ = g_SaveData.party.order[PARTY_ORDER_FIELD][hook_slot__];                 \
              PartyMember* hook_member__  = &g_Game.members[hook_slot__];                                           \
              if (hook_char_id__ != CHAR_ID_BLANK) {                                                                \
                  u8 hook_roster_slot__          = Seam_ReadU8(g_CharSlot, CHAR_ID_SLOT_COUNT, hook_char_id__, 0u); \
                  hook_member__->header.flags    = PARTY_MEMBER_FLAG_OCCUPIED;                                      \
                  hook_member__->character_index = hook_roster_slot__;                                              \
                  hook_member__->chr             = g_SaveData.characters[hook_roster_slot__];                       \
                  hook_member__->status.field.flags.unsigned_value &= 0xFE;                                         \
                  SELF_SET(hook_member__);                                                                          \
                  ((Actor*)hook_member__)->vars[2] = hook_slot__;                                                   \
                  Party_MemberLoadSprite(hook_char_id__, (u8)hook_slot__);                                          \
                  Party_SetFieldFlagsByStatus();                                                                    \
                  Script_Select(((Actor*)hook_member__)->direction);                                                \
              }                                                                                                     \
          }                                                                                                         \
          SELF_SET(hook_saved_self__);                                                                              \
      } while (0)

#endif

#endif /* HOOKS_MODS_PARTY_H */
