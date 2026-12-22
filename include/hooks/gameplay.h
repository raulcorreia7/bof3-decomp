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
  #define ENEMY_TRIGGER_CRITICAL(enemy)                                          \
      do {                                                                       \
          if (((enemy)->event_flags & ENEMY_EVENT_CRITICAL) && RANDOM_MASK(1)) { \
              g_Battle.flags |= BATTLE_STATE_CRITICAL;                           \
              Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2u);                \
          }                                                                      \
      } while (0)
  #define ENEMY_REPRISAL_THRESHOLD(enemy) (0x46)
#else
  #define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (Item_Add((category), (item), 1, 0) ? 0u : 1u)
  #define TURN_REGEN_ACTIVE(hp, ap)                     ((hp) != 0 || (ap) != 0)
  #define TURN_REGEN_FLAGS(hp, ap)                                \
      (((hp) != 0 ? (BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED) : 0) | \
       ((ap) != 0 ? (BATTLE_HIT_AP | BATTLE_HIT_AP_LANDED) : 0))
  #define TURN_REGEN_ENEMY(slot, retail_stmt)                                                                   \
      do {                                                                                                      \
          ENEMY_COMBATANT(slot).turn.hp_change =                                                                \
              (ENEMY_COMBATANT(slot).status & STATUS_UNK_0) ? -(ENEMY_COMBATANT(slot).stats.max_hp >> 1) : 0;   \
          ENEMY_COMBATANT(slot).turn.ap_change = 0;                                                             \
          HOOK_UPDATE(HOOK_TURN_REGEN_HP, ENEMY_COMBATANT(slot).turn.hp_change, (slot));                        \
          HOOK_UPDATE(HOOK_TURN_REGEN_AP, ENEMY_COMBATANT(slot).turn.ap_change, (slot));                        \
          if (TURN_REGEN_ACTIVE(ENEMY_COMBATANT(slot).turn.hp_change, ENEMY_COMBATANT(slot).turn.ap_change)) {  \
              ENEMY_COMBATANT(slot).header.mode = 6;                                                            \
              ENEMY_COMBATANT(slot).header.step = 5;                                                            \
              ENEMY_COMBATANT(slot).pick        = 0;                                                            \
              ENEMY_COMBATANT(slot).sub_step    = 0;                                                            \
              ENEMY_COMBATANT(slot).turn.target_flags =                                                         \
                  TURN_REGEN_FLAGS(ENEMY_COMBATANT(slot).turn.hp_change, ENEMY_COMBATANT(slot).turn.ap_change); \
              Battle_SetSlotPending(slot);                                                                      \
          }                                                                                                     \
      } while (0)
  #define ENEMY_TRIGGER_CRITICAL(enemy)                                                     \
      do {                                                                                  \
          u8 _base_crit = (((enemy)->event_flags & ENEMY_EVENT_CRITICAL) != 0u) ? 50u : 0u; \
          u8 _crit      = (u8)HOOK_VALUE(HOOK_CRIT_CHANCE, _base_crit, (enemy)->slot, 0);   \
          if ((_crit == _base_crit) ? (_base_crit != 0u && RANDOM_MASK(1))                  \
                                    : (_crit != 0u && (RANDOM_PERCENT()) < _crit)) {        \
              g_Battle.flags |= BATTLE_STATE_CRITICAL;                                      \
              Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2u);                           \
          }                                                                                 \
      } while (0)
  #define ENEMY_REPRISAL_THRESHOLD(enemy) HOOK_VALUE(HOOK_CRIT_CHANCE, 0x46, (enemy)->slot, 1)
#endif

/* Whether skill notes cost no Skill Ink: the ink check, its removal and the menu dimming all read this. */
#define SKILL_INK_FREE() HOOK_VALUE(HOOK_SKILL_INK_FREE, Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN))

/* Custom script bytecode opcode dispatch: nonzero handles the opcode and skips the retail switch. */
#ifndef HOOK_SCRIPT_OPCODE
  #if MATCHING
    #define HOOK_SCRIPT_OPCODE(ctx, op) (0)
  #else
    #define HOOK_SCRIPT_OPCODE(ctx, op) HOOK_EVENT(HOOK_CUSTOM_SCRIPT_OPCODE, (ctx), (op))
  #endif
#endif

#endif /* HOOKS_GAMEPLAY_H */
