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

#else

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
    return band;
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
    *ap_change = (ap_cost > 32767) ? 32767 : (s16)ap_cost;
    *ap        = (ap_cost <= 65535 && *ap > (u16)ap_cost) ? (u16)(*ap - (u16)ap_cost) : 0u;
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

#endif

#endif /* HOOKS_MODS_BATTLE_H */
