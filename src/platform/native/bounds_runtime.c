#include "platform/config.h"

#if !TARGET_PSX

  #include "platform/seams.h"

SEAM_HELPER int Seam_ResetInvalidFadeStep(u32 step, u32 limit, u8 fade_slot, u32 fade_count, int matches_owner,
                                          void (*free_fade)(u8), u8* flags, u8 clear_mask, u8* mode, u8 saved_mode,
                                          u8* step_out, u8 reset_step) {
    if (step < limit) {
        return 0;
    }
    if (fade_slot < fade_count && matches_owner) {
        free_fade(fade_slot);
    }
    *flags &= (u8)~clear_mask;
    *mode     = saved_mode;
    *step_out = reset_step;
    return 1;
}

SEAM_HELPER int Seam_CancelMissingBattleTarget(u8 type_index, u8 none_val, u8                           active_battler,
                                               void (*clear_pending)(u32), void (*cancel_turn)(u8), u8* actor_mode,
                                               int is_player, u8* actor_step, u8* phase_mode, u8 turns_mode,
                                               u8* phase_step, u8* phase_sub, u8* ui_step) {
    if (type_index != none_val) {
        return 0;
    }
    clear_pending(active_battler);
    cancel_turn(active_battler);
    *actor_mode = is_player ? 2 : 1;
    *actor_step = 0;
    *phase_mode = turns_mode;
    *phase_step = 0;
    *phase_sub  = 0;
    *ui_step    = 0;
    return 1;
}

SEAM_HELPER s32 Seam_TryFallbackFormationTarget(u8 party_count, u8 two_count, u8 three_count, u8 formation,
                                                u8 partial_limit, u8         full_limit, u8 (*is_blocked)(u32),
                                                int (*next_random)(void), u8 none_val) {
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
        if (!is_blocked(index)) {
            total++;
        }
    }
    if (total == 0) {
        return none_val;
    }
    pick    = (u8)(next_random() % total);
    running = 0;
    for (index = 0; index < party_count; index++) {
        if (is_blocked(index)) {
            continue;
        }
        running++;
        if (pick < running) {
            return index;
        }
    }
    return none_val;
}

SEAM_HELPER int Seam_IsPartyMemberMissing(s32 party_size, s32 slot_count, const u8* field_order, u32 char_id) {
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

SEAM_HELPER void Seam_CopyCardDirEntry(char* dst, const char* src, u32 max_length) {
    u32 i;

    if (max_length == 0u) {
        return;
    }
    for (i = 0u; i + 1u < max_length && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
}

#else
typedef int bof3_bounds_runtime_empty_tu;
#endif
