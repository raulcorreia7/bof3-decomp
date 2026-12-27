#ifndef HOOKS_MODS_BATTLE_H
#define HOOKS_MODS_BATTLE_H

#include "hooks/mods/dispatch.h"

#if MATCHING

  #define HOOK_ENEMY_CHIP_BAND(damage, band) \
      if ((damage) < 0)                      \
          (damage) = 0;                      \
      (band) = (damage) / -5;                \
      if ((damage) >= -4)                    \
          (band) = 0;                        \
      if ((damage) < -0x33)                  \
      (band) = 8
  #define HOOK_LEARN_ROLL_CHECK(odds_expr)       return (((RANDOM_MOD(odds_expr)) & BYTE_MASK) == 0)
  #define HOOK_RESCALE_ZERO_RESISTS_EARLY(enemy) ((void)0)
  #define HOOK_RESCALE_ZERO_RESISTS_LATE(enemy)                                \
      if ((enemy).turn.action_flags.value & BATTLER_ACTION_HOLY_RESIST_ZERO) { \
          (enemy).stats.resistances[RES_INDEX_HOLY] = 0;                       \
      }                                                                        \
      if ((enemy).turn.action_flags.value & BATTLER_ACTION_FIRE_RESIST_ZERO) { \
          (enemy).stats.resistances[RES_INDEX_FIRE] = 0;                       \
      }
  #define HOOK_STOP_TURNS_RESTORE(turn_order, turn_count, base, slot, restore_item)                 ((void)0)
  #define HOOK_STEP_DRAGON_AP(countdown, ap_cost_expr, member, set_pending, count_out, retail_body) retail_body
  #define HOOK_IMMUNITY_OWNER_PTR(current, member)                                                  ((u8*)(current))
  #define HOOK_REVIVE_IF(base, attacker, target, body)       \
      if ((RANDOM_MASK(3) != 0) && (((base) & 0x4000) != 0)) \
      body
  #define HOOK_ADJUST_STAT_CHANGE_DELTA(delta, attacker, target)    ((void)0)
  #define HOOK_STATUS_HIT_CHECK(ret_out, hit_pct, attacker, target) (ret_out) = (RANDOM_PERCENT()) >= (hit_pct)
  #define HOOK_CLAMP_DAMAGE_RANGE(val, retail_body)                 retail_body
  #define HOOK_CLAMP_DAMAGE_NONNEG(val, retail_body)                retail_body
  #define HOOK_CALC_HEAL_RETURN(damage)                             ((s16) - (damage))
  #define HOOK_GIVE_PARTY_EXP_SLOT(index, exp_gain)                                                                   \
      if (Battle_IsExpRecipient((index)) != 0u) {                                                                     \
          if ((g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[(index)].chr.character_id)].exp +         \
               (exp_gain)) <= 0x98967Eu) {                                                                            \
              g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[(index)].chr.character_id)].exp +=         \
                  (exp_gain);                                                                                         \
          } else {                                                                                                    \
              g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[(index)].chr.character_id)].exp = 9999999; \
          }                                                                                                           \
      }
  #define HOOK_ROUND_END_FAST_HP_WAIT(actor, step_expr) (step_expr)
  #define HOOK_ROUND_END_HEAL_SE(slot, play_stmt)       play_stmt
  #define HOOK_ROUND_END_NOTE_VOICES_BEFORE_REGEN()     ((void)0)
  #define HOOK_ROUND_END_WAIT_VOICES(voice_loop_stmt)   voice_loop_stmt
  #define HOOK_VALIDATE_DRAGON_FORM_SLOT(slot)          ((void)0)

#else

  #include "platform/safe_math.h"

SEAM_HELPER static inline s32 Hook_EnemyChipBand(s32* damage) {
    s32 band;

    if (HOOK_FIX(HOOK_FIX_ENEMY_CHIP_DAMAGE_BAND)) {
        band = *damage / -5;
        if (*damage >= -4) {
            band = 0;
        }
        if (*damage < -0x33) {
            band = 8;
        }
        if (*damage < 0) {
            *damage = 0;
        }
    } else {
        if (*damage < 0) {
            *damage = 0;
        }
        band = *damage / -5;
        if (*damage >= -4) {
            band = 0;
        }
        if (*damage < -0x33) {
            band = 8;
        }
    }
    return ClampS32(band, 0, 8);
}

  #define HOOK_ENEMY_CHIP_BAND(damage, band) ((band) = Hook_EnemyChipBand(&(damage)))

SEAM_HELPER static inline void Hook_ZeroRescaledResists(int apply, u32 action_flags, u32 holy_mask, u32 fire_mask,
                                                        u8* holy_res, u8* fire_res) {
    if (!apply) {
        return;
    }
    if (action_flags & holy_mask) {
        *holy_res = 0;
    }
    if (action_flags & fire_mask) {
        *fire_res = 0;
    }
}

SEAM_HELPER static inline int Hook_StepDragonAP(s32 countdown, s32 ap_cost, u8* mode, u8* step, u8* sub_step, u16* ap,
                                                s16* hp_change, s16* ap_change, u8* pick_flags, u8* target_flags,
                                                u8 ap_hit_flag) {
    if (ap_cost < 0) {
        ap_cost = 0;
    }
    if (countdown < ap_cost) {
        *mode     = 6;
        *step     = 4;
        *sub_step = 4;
        return 1;
    }
    *hp_change = 0;
    *ap_change = ClampS16(ap_cost, 0, S16_MAX);
    *ap        = (ap_cost <= (s32)U16_MAX) ? SubSatU16(*ap, (u32)ap_cost) : 0u;
    if (ap_cost != 0) {
        *step         = 5;
        *mode         = 6;
        *pick_flags   = 0;
        *sub_step     = 0;
        *target_flags = ap_hit_flag;
        return 1;
    }
    return 0;
}

SEAM_HELPER static inline int Hook_HitChanceMode(s32 pct) {
    if (pct >= 100) {
        return 1;
    }
    if (pct <= 0) {
        return -1;
    }
    return 0;
}

  #define HOOK_LEARN_ROLL_CHECK(odds_expr)                                    \
      do {                                                                    \
          s32 hook_odds__ = (s32)(odds_expr);                                 \
          return hook_odds__ > 0 && ((RANDOM_MOD(hook_odds__)) & 0xFFU) == 0; \
      } while (0)

  #define HOOK_RESCALE_ZERO_RESISTS_EARLY(enemy)                                                                       \
      Hook_ZeroRescaledResists(HOOK_FIX(HOOK_FIX_RESCALE_RESIST_ZERO), (enemy).turn.action_flags.value,                \
                               BATTLER_ACTION_HOLY_RESIST_ZERO, BATTLER_ACTION_FIRE_RESIST_ZERO,                       \
                               &(enemy).stats.resistances[RES_INDEX_HOLY], &(enemy).stats.resistances[RES_INDEX_FIRE])

  #define HOOK_RESCALE_ZERO_RESISTS_LATE(enemy)                                                                        \
      Hook_ZeroRescaledResists(!HOOK_FIX(HOOK_FIX_RESCALE_RESIST_ZERO), (enemy).turn.action_flags.value,               \
                               BATTLER_ACTION_HOLY_RESIST_ZERO, BATTLER_ACTION_FIRE_RESIST_ZERO,                       \
                               &(enemy).stats.resistances[RES_INDEX_HOLY], &(enemy).stats.resistances[RES_INDEX_FIRE])

  #define HOOK_STOP_TURNS_RESTORE(turn_order, turn_count, base, slot, restore_item) \
      do {                                                                          \
          if (HOOK_FIX(HOOK_FIX_STOP_TURNS_ITEM_RESTORE)) {                         \
              while ((slot) < (turn_count)) {                                       \
                  if ((turn_order)[slot] != GAME_NONE) {                            \
                      (restore_item)((turn_order)[slot]);                           \
                      (turn_order)[slot] = GAME_NONE;                               \
                  }                                                                 \
                  (base) += 1;                                                      \
                  (slot) = (base) & BYTE_MASK;                                      \
              }                                                                     \
              return;                                                               \
          }                                                                         \
      } while (0)

  #define HOOK_STEP_DRAGON_AP(countdown, ap_cost_expr, member, set_pending, count_out, retail_body)                  \
      do {                                                                                                           \
          if (Hook_StepDragonAP((s32)(countdown), (s32)(ap_cost_expr), &(member).header.mode, &(member).header.step, \
                                &(member).sub.sub_step, &(member).chr.ap, &(member).u.turn.hp_change,                \
                                &(member).u.turn.ap_change, &(member).pick.vars, &(member).u.turn.target_flags,      \
                                BATTLE_HIT_AP)) {                                                                    \
              (set_pending);                                                                                         \
              (count_out) += 1;                                                                                      \
          }                                                                                                          \
      } while (0)

  #define HOOK_IMMUNITY_OWNER_PTR(current, member)                                 \
      (HOOK_FIX(HOOK_FIX_STATUS_IMMUNITY_OWNER) ? (u8*)&(member) : (u8*)(current))

  #define HOOK_REVIVE_IF(base, attacker, target, body)                                                                \
      do {                                                                                                            \
          s32 hook_pct__  = (s32)HOOK_VALUE(HOOK_HIT_CHANCE, 75, (attacker), (target), 2);                            \
          int hook_mode__ = Hook_HitChanceMode(hook_pct__);                                                           \
          if ((hook_mode__ > 0 || (hook_mode__ == 0 && (RANDOM_PERCENT()) < hook_pct__)) && (((base) & 0x4000) != 0)) \
              body                                                                                                    \
      } while (0)

  #define HOOK_ADJUST_STAT_CHANGE_DELTA(delta, attacker, target)                     \
      ((delta) = (s16)HOOK_VALUE(HOOK_HIT_CHANCE, (delta), (attacker), (target), 4))

  #define HOOK_STATUS_HIT_CHECK(ret_out, hit_pct, attacker, target)                                               \
      do {                                                                                                        \
          s32 hook_pct__  = (s32)HOOK_VALUE(HOOK_HIT_CHANCE, (hit_pct), (attacker), (target), 3);                 \
          int hook_mode__ = Hook_HitChanceMode(hook_pct__);                                                       \
          (ret_out)       = (hook_mode__ > 0) ? 0 : ((hook_mode__ < 0) ? 1 : ((RANDOM_PERCENT()) >= hook_pct__)); \
      } while (0)

SEAM_HELPER static inline s32 Hook_ClampDamageRange(s32 val, s32 limit) {
    s32 clamped_limit = ClampS32(limit, 0, S16_MAX);
    return ClampS32(val, -clamped_limit, clamped_limit);
}

SEAM_HELPER static inline s32 Hook_ClampDamageNonNeg(s32 val, s32 limit) {
    s32 clamped_limit = ClampS32(limit, 0, S16_MAX);
    return ClampS32(val, 0, clamped_limit);
}

  #define HOOK_CLAMP_DAMAGE_RANGE(val, retail_body)                                                           \
      ((val) = Hook_ClampDamageRange((s32)(val), (s32)HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999))))

  #define HOOK_CLAMP_DAMAGE_NONNEG(val, retail_body)                                                           \
      ((val) = Hook_ClampDamageNonNeg((s32)(val), (s32)HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999))))

  #define HOOK_CALC_HEAL_RETURN(damage) ClampS16(-(damage), -32767, 32767)

  #define HOOK_GIVE_PARTY_EXP_SLOT(index, exp_gain)                                                 \
      do {                                                                                          \
          if (HOOK_VALUE(HOOK_EXP_RECIPIENT, (bool)Battle_IsExpRecipient((index)), (index))) {      \
              u32 hook_limit__ = (u32)HOOK_VALUE(HOOK_LIMIT_EXP, HOOK_CAP(exp, 9999999U));          \
              u8  hook_slot__  = Battle_GetCharacterSlot(g_Game.members[(index)].chr.character_id); \
              g_SaveData.characters[hook_slot__].exp =                                              \
                  AddSatU32(g_SaveData.characters[hook_slot__].exp, (exp_gain), hook_limit__);      \
          }                                                                                         \
      } while (0)

  #define HOOK_ROUND_END_FAST_HP_WAIT(actor, step_expr)                                   \
      (((g_Battle.phase.mode == BATTLE_MODE_ROUND_END) && ((actor)->header.mode == 6u) && \
        ((actor)->header.step == 5u))                                                     \
           ? 1u                                                                           \
           : (step_expr))

  #define HOOK_ROUND_END_HEAL_SE(slot, play_stmt)                                       \
      do {                                                                              \
          if (g_Battle.phase.mode != BATTLE_MODE_ROUND_END ||                           \
              (g_BattlePendingSlotFlags & ((1u << ((u32)(slot) & 0xFu)) - 1u)) == 0u) { \
              play_stmt;                                                                \
          }                                                                             \
      } while (0)

    /* Track whether reserved voices 16..23 were already silent when Battle_ApplyTurnDamage ran
 * in battle_round_end.c. If so, any active voices during Battle_WaitVoiceSlots (outcome == 0)
 * are solely bank-2 BATL_SE regen chimes (SPU 0x000520F0), disjoint from COMN_SE bank-1
 * (SPU 0x0003E0A0), so we avoid stalling 18-25 frames before returning to BATTLE_MODE_COMMANDS. */
  #if PSX_ABI
    #define HOOK_ROUND_END_NOTE_VOICES_BEFORE_REGEN()   ((void)0)
    #define HOOK_ROUND_END_WAIT_VOICES(voice_loop_stmt) voice_loop_stmt
  #else
SEAM_HELPER static inline u8* Hook_RoundEndVoicesClearFlag(void) {
    static u8 s_clear_before_regen = 0u;
    return &s_clear_before_regen;
}

    #define HOOK_ROUND_END_NOTE_VOICES_BEFORE_REGEN()                                           \
        do {                                                                                    \
            u8 hook_v__;                                                                        \
            u8 hook_clear__ = 1u;                                                               \
            for (hook_v__ = SND_RESERVED_VOICE_FIRST; hook_v__ < SND_VOICE_COUNT; hook_v__++) { \
                if (g_SndVoiceStatus[hook_v__] != 0) {                                          \
                    hook_clear__ = 0u;                                                          \
                    break;                                                                      \
                }                                                                               \
            }                                                                                   \
            *Hook_RoundEndVoicesClearFlag() = hook_clear__;                                     \
        } while (0)

    #define HOOK_ROUND_END_WAIT_VOICES(voice_loop_stmt)               \
        do {                                                          \
            u8* hook_flag__ = Hook_RoundEndVoicesClearFlag();         \
            if (g_Battle.outcome.result == 0 && *hook_flag__ != 0u) { \
                *hook_flag__ = 0u;                                    \
            } else {                                                  \
                voice_loop_stmt;                                      \
                *hook_flag__ = 0u;                                    \
            }                                                         \
        } while (0)
  #endif

  #define HOOK_VALIDATE_DRAGON_FORM_SLOT(slot)                                                        \
      do {                                                                                            \
          if ((slot) != GAME_NONE && ((u32)(slot) + 4u >= (u32)ARRAY_COUNT(g_BattleDragonArchives) || \
                                      g_BattleDragonArchives[(u32)(slot) + 4u][0] == NULL)) {         \
              (slot) = GAME_NONE;                                                                     \
          }                                                                                           \
      } while (0)

#endif

#endif /* HOOKS_MODS_BATTLE_H */
