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
  #define HOOK_COMPARE_EQUIP_BYTE(idx, current, member, field, expected)          \
      (((idx) & BYTE_MASK) < 3U && (current) != NULL                              \
           ? Port_CompareEquipByte((idx), (current)->chr.equip.field, (expected)) \
           : 1)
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

PORT_HELPER static inline s32 Hook_EnemyChipBand(s32* damage) {
    s32 band;

    if (damage == NULL) {
        return 0;
    }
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

PORT_HELPER static inline void Hook_ZeroRescaledResists(int apply, u32 action_flags, u32 holy_mask, u32 fire_mask,
                                                        u8* holy_res, u8* fire_res) {
    if (!apply) {
        return;
    }
    if ((action_flags & holy_mask) && holy_res != NULL) {
        *holy_res = 0;
    }
    if ((action_flags & fire_mask) && fire_res != NULL) {
        *fire_res = 0;
    }
}

PORT_HELPER static inline int Hook_StepDragonAP(s32 countdown, s32 ap_cost, u8* mode, u8* step, u8* sub_step, u16* ap,
                                                s16* hp_change, s16* ap_change, u8* pick_flags, u8* target_flags,
                                                u8 ap_hit_flag) {
    if (mode == NULL || step == NULL || sub_step == NULL || ap == NULL || hp_change == NULL || ap_change == NULL ||
        pick_flags == NULL || target_flags == NULL) {
        return 0;
    }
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

PORT_HELPER static inline int Hook_HitChanceMode(s32 pct) {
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

PORT_HELPER static inline int Hook_StopTurnsRestore(int fix_enabled, u8* turn_order, u32 turn_count, u32 max_turns,
                                                    s32* base, u32* slot, u8 none_val, void (*restore_item)(u32)) {
    u32 limit;

    if (!fix_enabled || turn_order == NULL || base == NULL || slot == NULL || restore_item == NULL) {
        return 0;
    }
    limit = turn_count < max_turns ? turn_count : max_turns;
    while (*slot < limit) {
        if (turn_order[*slot] != none_val) {
            restore_item(turn_order[*slot]);
            turn_order[*slot] = none_val;
        }
        *base += 1;
        *slot = (u32)*base & 0xFFu;
    }
    return 1;
}

  #define HOOK_STOP_TURNS_RESTORE(turn_order, turn_count, base, slot, restore_item)                          \
      if (Hook_StopTurnsRestore(HOOK_FIX(HOOK_FIX_STOP_TURNS_ITEM_RESTORE), (turn_order), (u32)(turn_count), \
                                (u32)ARRAY_COUNT(turn_order), &(base), &(slot), GAME_NONE, (restore_item)))  \
      return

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
  #define HOOK_COMPARE_EQUIP_BYTE(idx, current, member, field, expected)                                            \
      (((idx) & BYTE_MASK) < 3U                                                                                     \
           ? (HOOK_FIX(HOOK_FIX_STATUS_IMMUNITY_OWNER)                                                              \
                  ? Port_CompareEquipByte((idx), (member).chr.equip.field, (expected))                              \
                  : ((current) != NULL ? Port_CompareEquipByte((idx), (current)->chr.equip.field, (expected)) : 1)) \
           : 1)

  #define HOOK_REVIVE_IF(base, attacker, target, body)                                                                \
      do {                                                                                                            \
          s32 hook_pct__  = (s32)HOOK_VALUE(HOOK_HIT_CHANCE, 75, (attacker), (target), 2);                            \
          int hook_mode__ = Hook_HitChanceMode(hook_pct__);                                                           \
          if ((hook_mode__ > 0 || (hook_mode__ == 0 && (RANDOM_PERCENT()) < hook_pct__)) && (((base) & 0x4000) != 0)) \
              body                                                                                                    \
      } while (0)

  #define HOOK_ADJUST_STAT_CHANGE_DELTA(delta, attacker, target)                     \
      ((delta) = (s16)HOOK_VALUE(HOOK_HIT_CHANCE, (delta), (attacker), (target), 4))

PORT_HELPER static inline s32 Hook_StatusHitCheck(s32 hit_pct, s32 random_pct) {
    int mode = Hook_HitChanceMode(hit_pct);
    if (mode > 0) {
        return 0;
    }
    if (mode < 0) {
        return 1;
    }
    return random_pct >= hit_pct;
}

  #define HOOK_STATUS_HIT_CHECK(ret_out, hit_pct, attacker, target)                                          \
      ((ret_out) = Hook_StatusHitCheck((s32)HOOK_VALUE(HOOK_HIT_CHANCE, (hit_pct), (attacker), (target), 3), \
                                       (s32)(RANDOM_PERCENT())))

PORT_HELPER static inline s32 Hook_ClampDamageRange(s32 val, s32 limit) {
    s32 clamped_limit = ClampS32(limit, 0, S16_MAX);
    return ClampS32(val, -clamped_limit, clamped_limit);
}

PORT_HELPER static inline s32 Hook_ClampDamageNonNeg(s32 val, s32 limit) {
    s32 clamped_limit = ClampS32(limit, 0, S16_MAX);
    return ClampS32(val, 0, clamped_limit);
}

  #define HOOK_CLAMP_DAMAGE_RANGE(val, retail_body)                                                           \
      ((val) = Hook_ClampDamageRange((s32)(val), (s32)HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999))))

  #define HOOK_CLAMP_DAMAGE_NONNEG(val, retail_body)                                                           \
      ((val) = Hook_ClampDamageNonNeg((s32)(val), (s32)HOOK_VALUE(HOOK_LIMIT_DAMAGE, HOOK_CAP(damage, 9999))))

  #define HOOK_CALC_HEAL_RETURN(damage) ClampS16(-(damage), -32767, 32767)

PORT_HELPER static inline void Hook_ApplyPartyExpValue(u32* exp_out, s32 exp_gain, u32 limit) {
    if (exp_out == NULL) {
        return;
    }
    *exp_out = AddSatU32(*exp_out, exp_gain, limit);
}

  #define HOOK_GIVE_PARTY_EXP_SLOT(index, exp_gain)                                                      \
      if (HOOK_VALUE(HOOK_EXP_RECIPIENT, (bool)Battle_IsExpRecipient((index)), (index)))                 \
      Hook_ApplyPartyExpValue(                                                                           \
          &g_SaveData.characters[Battle_GetCharacterSlot(g_Game.members[(index)].chr.character_id)].exp, \
          (s32)(exp_gain), (u32)HOOK_VALUE(HOOK_LIMIT_EXP, HOOK_CAP(exp, 9999999U)))

PORT_HELPER static inline int Hook_RoundEndIsFastHPWait(u32 phase_mode, u32 round_end_mode, u8 actor_mode,
                                                        u8 actor_step) {
    return phase_mode == round_end_mode && actor_mode == 6u && actor_step == 5u;
}

  #define HOOK_ROUND_END_FAST_HP_WAIT(actor, step_expr)                                            \
      (Hook_RoundEndIsFastHPWait(g_Battle.phase.mode, BATTLE_MODE_ROUND_END, (actor)->header.mode, \
                                 (actor)->header.step)                                             \
           ? 1u                                                                                    \
           : (step_expr))

PORT_HELPER static inline int Hook_RoundEndShouldPlayHealSe(u32 phase_mode, u32 round_end_mode, u32 pending_flags,
                                                            u32 slot) {
    return phase_mode != round_end_mode || (pending_flags & ((1u << (slot & 0xFu)) - 1u)) == 0u;
}

  #define HOOK_ROUND_END_HEAL_SE(slot, play_stmt)                                                             \
      if (Hook_RoundEndShouldPlayHealSe(g_Battle.phase.mode, BATTLE_MODE_ROUND_END, g_BattlePendingSlotFlags, \
                                        (u32)(slot)))                                                         \
      play_stmt

    /* Track per-voice mask of reserved voices 16..23 that were already active when
 * Battle_ApplyTurnDamage ran in battle_round_end.c. During Battle_WaitVoiceSlots
 * with outcome == 0 (continuing to next round's commands), only wait on those
 * pre-existing voices rather than newly keyed bank-2 BATL_SE regen chimes,
 * avoiding 18-25 frame stalls before returning to BATTLE_MODE_COMMANDS. */
  #if PSX_ABI
    #define HOOK_ROUND_END_NOTE_VOICES_BEFORE_REGEN()   ((void)0)
    #define HOOK_ROUND_END_WAIT_VOICES(voice_loop_stmt) voice_loop_stmt
  #else
PORT_HELPER static inline u8* Hook_RoundEndPreRegenVoiceMask(void) {
    static u8 s_pre_regen_mask = 0u;
    return &s_pre_regen_mask;
}

PORT_HELPER static inline u8 Hook_RoundEndActiveVoiceMask(const s32* voice_status, u32 first_voice, u32 voice_count) {
    u8  mask = 0u;
    u32 voice;

    if (voice_status == NULL || first_voice >= voice_count) {
        return 0u;
    }
    for (voice = first_voice; voice < voice_count && (voice - first_voice) < 8u; voice++) {
        if (voice_status[voice] != 0) {
            mask |= (u8)(1u << (voice - first_voice));
        }
    }
    return mask;
}

PORT_HELPER static inline int Hook_RoundEndHasBlockingVoice(const s32* voice_status, u32 first_voice, u32 voice_count,
                                                            s32 outcome_result, u8* pre_mask) {
    u8 active    = Hook_RoundEndActiveVoiceMask(voice_status, first_voice, voice_count);
    u8 wait_mask = (outcome_result != 0) ? 0xFFu : (pre_mask != NULL ? *pre_mask : 0u);

    if ((active & wait_mask) != 0u) {
        return 1;
    }
    if (pre_mask != NULL) {
        *pre_mask = 0u;
    }
    return 0;
}

    #define HOOK_ROUND_END_NOTE_VOICES_BEFORE_REGEN()                                                   \
        (*Hook_RoundEndPreRegenVoiceMask() =                                                            \
             Hook_RoundEndActiveVoiceMask(g_SndVoiceStatus, SND_RESERVED_VOICE_FIRST, SND_VOICE_COUNT))

    #define HOOK_ROUND_END_WAIT_VOICES(voice_loop_stmt)                                                     \
        do {                                                                                                \
            (void)sizeof(i);                                                                                \
            if (Hook_RoundEndHasBlockingVoice(g_SndVoiceStatus, SND_RESERVED_VOICE_FIRST, SND_VOICE_COUNT,  \
                                              g_Battle.outcome.result, Hook_RoundEndPreRegenVoiceMask())) { \
                return;                                                                                     \
            }                                                                                               \
        } while (0)
  #endif

PORT_HELPER static inline u8 Hook_ValidateDragonFormSlotValue(u8 slot, u8 none_val, u32 archive_count, int has_entry) {
    if (slot != none_val && ((u32)slot + 4u >= archive_count || !has_entry)) {
        return none_val;
    }
    return slot;
}

  #define HOOK_VALIDATE_DRAGON_FORM_SLOT(slot)                                                                    \
      ((slot) = Hook_ValidateDragonFormSlotValue((u8)(slot), GAME_NONE, (u32)ARRAY_COUNT(g_BattleDragonArchives), \
                                                 ((u32)(slot) + 4u < (u32)ARRAY_COUNT(g_BattleDragonArchives)) && \
                                                     (g_BattleDragonArchives[(u32)(slot) + 4u][0] != NULL)))

#endif

#endif /* HOOKS_MODS_BATTLE_H */
