#ifndef PLATFORM_SEAMS_H
#define PLATFORM_SEAMS_H

#include "platform/config.h"
#include "platform/types.h"

/*
 * Native-portability safety seams for retail defects and out-of-bounds guards.
 *
 * Under MATCHING=1 every seam expands to nothing (or the exact retail
 * expression) so GCC 2.7.2 emits byte-identical PS1 machine code. Under
 * !MATCHING each seam delegates cleanly to a typed static inline helper so
 * retail function bodies remain single readable statements with no inline
 * multi-statement PORT(...)/FIX(...) blocks.
 */
#if MATCHING

#define Psx_ClampU8(value_ptr, max_value)                       ((void)0)
#define Psx_EnemyBattlerIndex(slot, party_count)                (slot)
#define Psx_SafeShopCountMax(zenny, price, stack_max)           ((zenny) / (u32)(price))
#define Psx_ReturnZeroProjectionIfZeroDepth(vz, out_xy)         ((void)0)
#define Psx_ReturnZeroIfZeroTimer(timer, vel_z_ptr)             ((void)0)
#define Psx_ReturnZeroIfNullExamine(record, dir_ptr, saved_dir) ((void)0)
#define Psx_ActorExamineNullOrContinue(record, msg_id, req_ptr, req_val, step_ptr, set_step, msg_fn) ((void)0)
#define Psx_GameFadeGuardStepOrContinue(step, limit, fade_slot, fade_count, matches_owner, free_fn, flags_ptr, mask, \
                                        mode_ptr, saved_mode, step_ptr, reset_step)                                  \
    ((void)0)
#define Psx_IdentifyGuardTargetOrContinue(selector, party_count, combatant_count, pick_vars_ptr) ((void)0)
#define Psx_BattleGuardNoTargetOrContinue(type_index, none_val, active_battler, clear_pending, cancel_turn,      \
                                          actor_mode_ptr, is_player, actor_step_ptr, phase_mode_ptr, turns_mode, \
                                          phase_step_ptr, phase_sub_ptr, ui_step_ptr)                            \
    ((void)0)
#define Psx_BattleGuardEffectTargetOrContinue(type_index, combatant_count, action_id, load_effect, ui_step_ptr) \
    ((void)0)
#define Psx_BattleFallbackFormationTargetOrContinue(party_count, two_count, three_count, formation, partial_limit, \
                                                    full_limit, is_blocked_fn, rand_mod_fn, none_val)              \
    ((void)0)
#define Psx_PartyRemoveGuardOrContinue(party_size, slot_count, field_order, char_id) ((void)0)

#else

static inline void Psx_ClampU8Value(u8* value_ptr, u8 max_value) {
    if (*value_ptr > max_value) {
        *value_ptr = max_value;
    }
}

static inline u32 Psx_SafeShopCountMaxValue(u32 zenny, s32 price, u32 stack_max) {
    if (price <= 0) {
        return stack_max;
    }
    return zenny / (u32)price;
}

static inline int Psx_HandleZeroProjectionDepth(s32 vz, s16* out_xy) {
    if (vz != 0) {
        return 0;
    }
    out_xy[0] = 0;
    out_xy[1] = 0;
    return 1;
}

static inline int Psx_HandleZeroMoveTimer(u8 timer, s32* vel_z_ptr) {
    if (timer != 0) {
        return 0;
    }
    *vel_z_ptr = 0;
    return 1;
}

static inline int Psx_HandleNullExamineCheck(const void* record, u8* dir_ptr, u8 saved_dir) {
    if (record != NULL) {
        return 0;
    }
    *dir_ptr = saved_dir;
    return 1;
}

static inline int Psx_HandleNullExamineAction(const void* record, s32 msg_id, u8* req_ptr, u8 req_val, u8* step_ptr,
                                              s32 set_step, void (*msg_fn)(s32)) {
    if (record != NULL) {
        return 0;
    }
    msg_fn(msg_id);
    *req_ptr = req_val;
    if (set_step >= 0) {
        *step_ptr = (u8)set_step;
    } else {
        *step_ptr += 1;
    }
    return 1;
}

static inline int Psx_HandleInvalidFadeStep(u32 step, u32 limit, u8 fade_slot, u32 fade_count, int matches_owner,
                                            void (*free_fn)(u8), u8* flags_ptr, u8 clear_mask, u8* mode_ptr,
                                            u8 saved_mode, u8* step_ptr, u8 reset_step) {
    if (step < limit) {
        return 0;
    }
    if (fade_slot < fade_count && matches_owner) {
        free_fn(fade_slot);
    }
    *flags_ptr &= (u8)~clear_mask;
    *mode_ptr = saved_mode;
    *step_ptr = reset_step;
    return 1;
}

static inline int Psx_HandleInvalidIdentifyTarget(u8 selector, u8 party_count, u8 combatant_count, u8* pick_vars_ptr) {
    if (selector >= party_count && selector < combatant_count) {
        return 0;
    }
    *pick_vars_ptr = 0;
    return 1;
}

static inline int Psx_HandleBattleMissingTarget(u8 type_index, u8 none_val, u8                           active_battler,
                                                void (*clear_pending)(u32), void (*cancel_turn)(u8), u8* actor_mode_ptr,
                                                int is_player, u8* actor_step_ptr, u8* phase_mode_ptr, u8 turns_mode,
                                                u8* phase_step_ptr, u8* phase_sub_ptr, u8* ui_step_ptr) {
    if (type_index != none_val) {
        return 0;
    }
    clear_pending(active_battler);
    cancel_turn(active_battler);
    *actor_mode_ptr = is_player ? 2 : 1;
    *actor_step_ptr = 0;
    *phase_mode_ptr = turns_mode;
    *phase_step_ptr = 0;
    *phase_sub_ptr  = 0;
    *ui_step_ptr    = 0;
    return 1;
}

static inline int Psx_HandleBattleEffectTarget(u8 type_index, u8 combatant_count, s32 action_id,
                                               void (*load_effect)(s32), u8* ui_step_ptr) {
    if (type_index < combatant_count) {
        return 0;
    }
    load_effect(action_id);
    *ui_step_ptr += 1;
    return 1;
}

static inline s32 Psx_TryFallbackFormationTarget(u8 party_count, u8 two_count, u8 three_count, u8 formation,
                                                 u8 partial_limit, u8     full_limit, u8 (*is_blocked_fn)(u32),
                                                 int (*rand_fn)(void), u8 none_val) {
    u8 formation_limit;
    u8 total;
    u8 running;
    u8 index;
    u8 pick;

    if (party_count != two_count && party_count != three_count) {
        return -1;
    }
    formation_limit = (party_count == two_count) ? partial_limit : full_limit;
    if (formation < formation_limit) {
        return -1;
    }
    total = 0;
    for (index = 0; index < party_count; index++) {
        if (!is_blocked_fn(index)) {
            total++;
        }
    }
    if (total == 0) {
        return none_val;
    }
    pick    = (u8)(rand_fn() % total);
    running = 0;
    for (index = 0; index < party_count; index++) {
        if (is_blocked_fn(index)) {
            continue;
        }
        running++;
        if (pick < running) {
            return index;
        }
    }
    return none_val;
}

static inline int Psx_IsPartyMemberMissing(s32 party_size, s32 slot_count, const u8* field_order, u8 char_id) {
    s32 slot;

    if (party_size <= 0 || party_size > slot_count) {
        return 1;
    }
    for (slot = 0; slot < party_size; slot++) {
        if (field_order[slot] == char_id) {
            return 0;
        }
    }
    return 1;
}

#define Psx_ClampU8(value_ptr, max_value)             Psx_ClampU8Value((value_ptr), (max_value))
#define Psx_EnemyBattlerIndex(slot, party_count)      ((slot) - (party_count))
#define Psx_SafeShopCountMax(zenny, price, stack_max) Psx_SafeShopCountMaxValue((zenny), (price), (stack_max))

#define Psx_ReturnZeroProjectionIfZeroDepth(vz, out_xy)      \
    do {                                                     \
        if (Psx_HandleZeroProjectionDepth((vz), (out_xy))) { \
            return;                                          \
        }                                                    \
    } while (0)

#define Psx_ReturnZeroIfZeroTimer(timer, vel_z_ptr)          \
    do {                                                     \
        if (Psx_HandleZeroMoveTimer((timer), (vel_z_ptr))) { \
            return 0;                                        \
        }                                                    \
    } while (0)

#define Psx_ReturnZeroIfNullExamine(record, dir_ptr, saved_dir)             \
    do {                                                                    \
        if (Psx_HandleNullExamineCheck((record), (dir_ptr), (saved_dir))) { \
            return 0;                                                       \
        }                                                                   \
    } while (0)

#define Psx_ActorExamineNullOrContinue(record, msg_id, req_ptr, req_val, step_ptr, set_step, msg_fn)                   \
    do {                                                                                                               \
        if (Psx_HandleNullExamineAction((record), (msg_id), (req_ptr), (req_val), (step_ptr), (set_step), (msg_fn))) { \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)

#define Psx_GameFadeGuardStepOrContinue(step, limit, fade_slot, fade_count, matches_owner, free_fn, flags_ptr, mask, \
                                        mode_ptr, saved_mode, step_ptr, reset_step)                                  \
    do {                                                                                                             \
        if (Psx_HandleInvalidFadeStep((step), (limit), (fade_slot), (fade_count), (matches_owner), (free_fn),        \
                                      (flags_ptr), (mask), (mode_ptr), (saved_mode), (step_ptr), (reset_step))) {    \
            return;                                                                                                  \
        }                                                                                                            \
    } while (0)

#define Psx_IdentifyGuardTargetOrContinue(selector, party_count, combatant_count, pick_vars_ptr)              \
    do {                                                                                                      \
        if (Psx_HandleInvalidIdentifyTarget((selector), (party_count), (combatant_count), (pick_vars_ptr))) { \
            return;                                                                                           \
        }                                                                                                     \
    } while (0)

#define Psx_BattleGuardNoTargetOrContinue(type_index, none_val, active_battler, clear_pending, cancel_turn,           \
                                          actor_mode_ptr, is_player, actor_step_ptr, phase_mode_ptr, turns_mode,      \
                                          phase_step_ptr, phase_sub_ptr, ui_step_ptr)                                 \
    do {                                                                                                              \
        if (Psx_HandleBattleMissingTarget((type_index), (none_val), (active_battler), (clear_pending), (cancel_turn), \
                                          (actor_mode_ptr), (is_player), (actor_step_ptr), (phase_mode_ptr),          \
                                          (turns_mode), (phase_step_ptr), (phase_sub_ptr), (ui_step_ptr))) {          \
            return;                                                                                                   \
        }                                                                                                             \
    } while (0)

#define Psx_BattleGuardEffectTargetOrContinue(type_index, combatant_count, action_id, load_effect, ui_step_ptr) \
    do {                                                                                                        \
        if (Psx_HandleBattleEffectTarget((type_index), (combatant_count), (action_id), (load_effect),           \
                                         (ui_step_ptr))) {                                                      \
            return;                                                                                             \
        }                                                                                                       \
    } while (0)

#define Psx_BattleFallbackFormationTargetOrContinue(party_count, two_count, three_count, formation, partial_limit,  \
                                                    full_limit, is_blocked_fn, rand_mod_fn, none_val)               \
    do {                                                                                                            \
        s32 fallback_target_ =                                                                                      \
            Psx_TryFallbackFormationTarget((party_count), (two_count), (three_count), (formation), (partial_limit), \
                                           (full_limit), (is_blocked_fn), (rand_mod_fn), (none_val));               \
        if (fallback_target_ >= 0) {                                                                                \
            return (u8)fallback_target_;                                                                            \
        }                                                                                                           \
    } while (0)

#define Psx_PartyRemoveGuardOrContinue(party_size, slot_count, field_order, char_id)          \
    do {                                                                                      \
        if (Psx_IsPartyMemberMissing((party_size), (slot_count), (field_order), (char_id))) { \
            return;                                                                           \
        }                                                                                     \
    } while (0)

#endif

#endif
