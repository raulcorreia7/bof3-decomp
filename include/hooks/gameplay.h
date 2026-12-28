#ifndef HOOKS_GAMEPLAY_H
#define HOOKS_GAMEPLAY_H

#include "hooks/mods.h"
#include "platform/config.h"

#if MATCHING && defined(HOOK_SCRIPT_OPCODE)
  #error "Host gameplay hooks are invalid in a matching build"
#endif

/* GCC 2.7.2 reserves stack space even for a call in an unreachable branch. */
#if MATCHING
  #define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (1u)
  #define TURN_REGEN_ACTIVE(hp, ap)                     ((s16)(hp) != 0)
  #define TURN_REGEN_FLAGS(hp, ap)                      (BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED)
  #define TURN_REGEN_ENEMY(slot, retail_stmt)           retail_stmt
  #define ENEMY_TRIGGER_CRITICAL(enemy)                                      \
      if (((enemy)->event_flags & ENEMY_EVENT_CRITICAL) && RANDOM_MASK(1)) { \
          g_Battle.flags |= BATTLE_STATE_CRITICAL;                           \
          Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2u);                \
      }
  #define ENEMY_REPRISAL_THRESHOLD(enemy) (0x46)
#else
SEAM_HELPER static inline u8 Hook_TurnRegenFlags(s32 hp, s32 ap, u8 hp_flags, u8 ap_flags) {
    return (u8)(((hp != 0) ? hp_flags : 0u) | ((ap != 0) ? ap_flags : 0u));
}

SEAM_HELPER static inline int Hook_ApplyEnemyTurnRegen(s16 hp_change, s16 ap_change, u8* mode, u8* step, u8* pick,
                                                       u8* sub_step, u8* target_flags, u8 hp_flags, u8 ap_flags) {
    if (hp_change == 0 && ap_change == 0) {
        return 0;
    }
    if (mode == NULL || step == NULL || pick == NULL || sub_step == NULL || target_flags == NULL) {
        return 0;
    }
    *mode         = 6;
    *step         = 5;
    *pick         = 0;
    *sub_step     = 0;
    *target_flags = Hook_TurnRegenFlags(hp_change, ap_change, hp_flags, ap_flags);
    return 1;
}

SEAM_HELPER static inline u8 Hook_EnemyCritBase(u32 event_flags, u32 crit_mask) {
    return ((event_flags & crit_mask) != 0u) ? 50u : 0u;
}

  #define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (Item_Add((category), (item), 1, 0) ? 0u : 1u)
  #define TURN_REGEN_ACTIVE(hp, ap)                     ((hp) != 0 || (ap) != 0)
  #define TURN_REGEN_FLAGS(hp, ap)                                                                                    \
      Hook_TurnRegenFlags((hp), (ap), (BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED), (BATTLE_HIT_AP | BATTLE_HIT_AP_LANDED))
  #define TURN_REGEN_ENEMY(slot, retail_stmt)                                                                     \
      do {                                                                                                        \
          s32 hook_slot__                             = (s32)(slot);                                              \
          ENEMY_COMBATANT(hook_slot__).turn.hp_change = (ENEMY_COMBATANT(hook_slot__).status & STATUS_REGEN_HALF) \
                                                            ? -(ENEMY_COMBATANT(hook_slot__).stats.max_hp >> 1)   \
                                                            : 0;                                                  \
          ENEMY_COMBATANT(hook_slot__).turn.ap_change = 0;                                                        \
          HOOK_UPDATE(HOOK_TURN_REGEN_HP, ENEMY_COMBATANT(hook_slot__).turn.hp_change, hook_slot__);              \
          HOOK_UPDATE(HOOK_TURN_REGEN_AP, ENEMY_COMBATANT(hook_slot__).turn.ap_change, hook_slot__);              \
          if (Hook_ApplyEnemyTurnRegen(                                                                           \
                  ENEMY_COMBATANT(hook_slot__).turn.hp_change, ENEMY_COMBATANT(hook_slot__).turn.ap_change,       \
                  &ENEMY_COMBATANT(hook_slot__).header.mode, &ENEMY_COMBATANT(hook_slot__).header.step,           \
                  &ENEMY_COMBATANT(hook_slot__).pick, &ENEMY_COMBATANT(hook_slot__).sub_step,                     \
                  &ENEMY_COMBATANT(hook_slot__).turn.target_flags, (BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED),        \
                  (BATTLE_HIT_AP | BATTLE_HIT_AP_LANDED))) {                                                      \
              Battle_SetSlotPending(hook_slot__);                                                                 \
          }                                                                                                       \
      } while (0)
  #define ENEMY_TRIGGER_CRITICAL(enemy)                                                                      \
      do {                                                                                                   \
          EnemyBattler* hook_enemy__ = (enemy);                                                              \
          u8            hook_base__  = Hook_EnemyCritBase(hook_enemy__->event_flags, ENEMY_EVENT_CRITICAL);  \
          u8            hook_crit__  = (u8)HOOK_VALUE(HOOK_CRIT_CHANCE, hook_base__, hook_enemy__->slot, 0); \
          if ((hook_crit__ == hook_base__) ? (hook_base__ != 0u && RANDOM_MASK(1))                           \
                                           : (hook_crit__ != 0u && (RANDOM_PERCENT()) < hook_crit__)) {      \
              g_Battle.flags |= BATTLE_STATE_CRITICAL;                                                       \
              Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2u);                                            \
          }                                                                                                  \
      } while (0)
  #define ENEMY_REPRISAL_THRESHOLD(enemy) HOOK_VALUE(HOOK_CRIT_CHANCE, 0x46, (enemy)->slot, 1)
#endif

/* Whether skill notes cost no Skill Ink: the ink check, its removal and the menu dimming all read this. */
#if MATCHING
  #define SKILL_INK_FREE() Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN)
#else
  #define SKILL_INK_FREE() HOOK_VALUE(HOOK_SKILL_INK_FREE, Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN))
#endif

/* Custom script bytecode opcode dispatch: nonzero handles the opcode and skips the retail switch. */
#ifndef HOOK_SCRIPT_OPCODE
  #if MATCHING
    #define HOOK_SCRIPT_OPCODE(ctx, op) (0)
  #else
    #define HOOK_SCRIPT_OPCODE(ctx, op) HOOK_EVENT(HOOK_CUSTOM_SCRIPT_OPCODE, (ctx), (op))
  #endif
#endif

#endif /* HOOKS_GAMEPLAY_H */
