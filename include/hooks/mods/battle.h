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

  #define HOOK_LEARN_ROLL_CHECK(odds_expr)                       \
      do {                                                       \
          s32 hook_learn_odds__ = (s32)(odds_expr);              \
          if (hook_learn_odds__ <= 0) {                          \
              return 0;                                          \
          }                                                      \
          return ((RANDOM_MOD(hook_learn_odds__)) & 0xFFU) == 0; \
      } while (0)

  #define HOOK_RESCALE_ZERO_RESISTS_EARLY(enemy)                                       \
      do {                                                                             \
          if (HOOK_FIX(HOOK_FIX_RESCALE_RESIST_ZERO)) {                                \
              if ((enemy).turn.action_flags.value & BATTLER_ACTION_HOLY_RESIST_ZERO) { \
                  (enemy).stats.resistances[RES_INDEX_HOLY] = 0;                       \
              }                                                                        \
              if ((enemy).turn.action_flags.value & BATTLER_ACTION_FIRE_RESIST_ZERO) { \
                  (enemy).stats.resistances[RES_INDEX_FIRE] = 0;                       \
              }                                                                        \
          }                                                                            \
      } while (0)

  #define HOOK_RESCALE_ZERO_RESISTS_LATE(enemy)                                        \
      do {                                                                             \
          if (!HOOK_FIX(HOOK_FIX_RESCALE_RESIST_ZERO)) {                               \
              if ((enemy).turn.action_flags.value & BATTLER_ACTION_HOLY_RESIST_ZERO) { \
                  (enemy).stats.resistances[RES_INDEX_HOLY] = 0;                       \
              }                                                                        \
              if ((enemy).turn.action_flags.value & BATTLER_ACTION_FIRE_RESIST_ZERO) { \
                  (enemy).stats.resistances[RES_INDEX_FIRE] = 0;                       \
              }                                                                        \
          }                                                                            \
      } while (0)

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

  #define HOOK_STEP_DRAGON_AP(countdown, ap_cost_expr, member, set_pending, count_out, retail_body) \
      do {                                                                                          \
          s32 hook_ap_cost__ = (s32)(ap_cost_expr);                                                 \
          if (hook_ap_cost__ < 0) {                                                                 \
              hook_ap_cost__ = 0;                                                                   \
          }                                                                                         \
          if ((s32)(countdown) < hook_ap_cost__) {                                                  \
              (member).header.mode  = 6;                                                            \
              (member).header.step  = 4;                                                            \
              (member).sub.sub_step = 4;                                                            \
              (set_pending);                                                                        \
              (count_out) += 1;                                                                     \
          } else {                                                                                  \
              (member).u.turn.hp_change = 0;                                                        \
              (member).u.turn.ap_change = 0;                                                        \
              (member).chr.ap -= (u16)hook_ap_cost__;                                               \
              (member).u.turn.ap_change = (s16)hook_ap_cost__;                                      \
              if (hook_ap_cost__ != 0) {                                                            \
                  (member).header.step         = 5;                                                 \
                  (member).header.mode         = 6;                                                 \
                  (member).pick.vars           = 0;                                                 \
                  (member).sub.sub_step        = 0;                                                 \
                  (member).u.turn.target_flags = BATTLE_HIT_AP;                                     \
                  (set_pending);                                                                    \
                  (count_out) += 1;                                                                 \
              }                                                                                     \
          }                                                                                         \
      } while (0)

  #define HOOK_IMMUNITY_OWNER_PTR(current, member)                                 \
      (HOOK_FIX(HOOK_FIX_STATUS_IMMUNITY_OWNER) ? (u8*)&(member) : (u8*)(current))

  #define HOOK_REVIVE_IF(base, attacker, target, body)                                                            \
      do {                                                                                                        \
          s32 hook_pct__ = (s32)HOOK_VALUE(HOOK_HIT_CHANCE, 75, (attacker), (target), 2);                         \
          s32 hook_hit__ = (hook_pct__ >= 100) ? 1 : ((hook_pct__ <= 0) ? 0 : ((RANDOM_PERCENT()) < hook_pct__)); \
          if (hook_hit__ && (((base) & 0x4000) != 0))                                                             \
              body                                                                                                \
      } while (0)

  #define HOOK_ADJUST_STAT_CHANGE_DELTA(delta, attacker, target)                     \
      ((delta) = (s16)HOOK_VALUE(HOOK_HIT_CHANCE, (delta), (attacker), (target), 4))

  #define HOOK_STATUS_HIT_CHECK(ret_out, hit_pct, attacker, target)                              \
      do {                                                                                       \
          s32 hook_pct__ = (s32)HOOK_VALUE(HOOK_HIT_CHANCE, (hit_pct), (attacker), (target), 3); \
          if (hook_pct__ >= 100) {                                                               \
              (ret_out) = 0;                                                                     \
          } else if (hook_pct__ <= 0) {                                                          \
              (ret_out) = 1;                                                                     \
          } else {                                                                               \
              (ret_out) = (RANDOM_PERCENT()) >= hook_pct__;                                      \
          }                                                                                      \
      } while (0)

#endif

#endif /* HOOKS_MODS_BATTLE_H */
