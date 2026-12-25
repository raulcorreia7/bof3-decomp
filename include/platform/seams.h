#ifndef PLATFORM_SEAMS_H
#define PLATFORM_SEAMS_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/*
 * Portability and safety seams for retail defects, UB, and out-of-bounds guards.
 *
 * Under MATCHING=1 every seam expands to the exact retail expression (or to
 * nothing) so GCC 2.7.2 emits byte-identical PS1 machine code. Under !MATCHING
 * each seam delegates to a typed static inline helper so retail function bodies
 * stay single readable statements with no inline multi-statement PORT/FIX blocks.
 *
 * Sections:
 *   1. Arithmetic & Packing
 *   2. Pointer & Buffer Bounds
 *   3. Control-Flow Safety Guards
 */
#if MATCHING

  /* --------------------------------------------------------------------------
   * 1. Arithmetic & Packing
   * -------------------------------------------------------------------------- */
  #define SEAM_EXPR(matching_expr, port_expr)            (matching_expr)
  #define SEAM_TO_COORD(n)                               ((n) << 16)
  #define SEAM_TILE1_X0(tile)                            (*(s16*)&((u8*)(tile))[0x8])
  #define SEAM_TILE1_Y0(tile)                            (*(s16*)&((u8*)(tile))[0xA])
  #define Seam_ActorStateWordLE32(vel_x, battlers)       (*(u32*)(uptr)(vel_x))
  #define Seam_EnemyBattlerIndex(slot, party_count)      (slot)
  #define Seam_SafeShopCountMax(zenny, price, stack_max) ((zenny) / (u32)(price))
  #define Seam_SafeDiv(num, den)                         ((num) / (den))
  #define Seam_SafeDivAssign(lhs, den)                   ((lhs) /= (den))
  #define Seam_SafeDivU32(num, den)                      ((num) / (den))
  #define Seam_SafeMod(val, den)                         ((val) % (den))
  #define Seam_SafeRem(val, den)                         ((val) % (den))
  #define Seam_SafeModU32(val, den)                      ((val) % (den))
  #define Seam_ShlI32(value, shift)                      ((value) << (shift))
  #define Seam_PackedS8(bytes, byte_index)               ((*(s32*)(bytes) << ((3 - (byte_index)) * 8)) >> 24)
  #define Seam_CompareEquipByte(idx, gear, expected)     0
  #define Seam_AddPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          (fade)[slot].offset.r += (red);                                \
          (fade)[slot].offset.g += (green);                              \
          (fade)[slot].offset.b += (blue);                               \
      } while (0)
  #define Seam_SubPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          (fade)[slot].offset.r -= (red);                                \
          (fade)[slot].offset.g -= (green);                              \
          (fade)[slot].offset.b -= (blue);                               \
      } while (0)

  /* --------------------------------------------------------------------------
   * 2. Pointer & Buffer Bounds
   * -------------------------------------------------------------------------- */
  #define Seam_TextVarCursor(base, slot, slots, shift) (((u8*)(base) - 1) + ((slot) << (shift)))
  #define Seam_ClearHighLowGuesses(i, ptr, guesses, count, end) \
      do {                                                      \
          (i)   = (count) - 1;                                  \
          (ptr) = (end);                                        \
          do {                                                  \
              *(ptr) = 0;                                       \
              (i) -= 1;                                         \
              (ptr) -= 1;                                       \
          } while ((i) >= 0);                                   \
      } while (0)
  #define Seam_ClampU8(value, max_value)               ((void)0)
  #define Seam_InBounds(index, count)                  1
  #define Seam_IndexOrFallback(index, count, fallback) (index)
  #define Seam_ReadU8(table, count, index, fallback)   ((table)[(index)])
  #define Seam_GridInBounds(x, y, width, height)       1
  #define Seam_GridReadU8(grid, x, y, width, height)   (((grid) + (y) * (width))[x])
  #define Seam_GridWriteU8(grid, x, y, width, height, value) \
      do {                                                   \
          ((grid) + (y) * (width))[x] = (value);             \
      } while (0)
  #define Seam_ClampS16(value, min_value, max_value)             (value)
  #define Seam_UnsignedToS16(value)                              (value)
  #define Seam_SubSatU16(left, right)                            ((left) - (right))
  #define Seam_SubSatU32(left, right)                            ((left) - (right))
  #define Seam_MulSatU32(left, right)                            ((left) * (right))
  #define Seam_AddSatU32(current, delta, limit)                  ((current) + (delta))
  #define Seam_LerpRatioU32(value, start, end, scale)            (((value) - (start)) * (scale) / ((end) - (start)))
  #define Seam_BytesDiffer(left, right, count)                   0
  #define Seam_DeferDrainApply()                                 0
  #define Seam_NegUnsignedToS16(value)                           (-(value))
  #define Seam_LoopInBounds(step, upper, count)                  ((step) <= (upper))
  #define Seam_PartySpriteSlot(index, slot)                      (index)
  #define Seam_OrderChanged(allow, previous, current, count)     0
  #define Seam_PartyActorSlot(slot, count)                       slot
  #define Seam_TurnRampSlot(slot, count)                         slot
  #define Seam_TurnRampSlotU32(slot, count)                      slot
  #define Seam_ActorSlotValid(slot, count)                       1
  #define Seam_WorldMapRegionIndex(idx, count)                   (idx)
  #define Seam_MapGridCell(grid, x, y, width, height)            ((grid) + (y) * (width))[x]

  /* --------------------------------------------------------------------------
   * 3. Control-Flow Safety Guards
   * -------------------------------------------------------------------------- */
  #define Seam_ReturnIfZeroDepth(vz, out_xy)                     ((void)0)
  #define Seam_ReturnIfZeroMoveTimer(timer, vel_z)               ((void)0)
  #define Seam_ReturnIfNullExamine(record, direction, saved_dir) ((void)0)
  #define Seam_GuardNullExamineAction(record, msg_id, request, req_val, step, set_step, request_message) ((void)0)
  #define Seam_GuardFadeStep(step, limit, fade_slot, fade_count, matches_owner, free_fade, flags, mask, mode, \
                             saved_mode, step_out, reset_step)                                                \
      ((void)0)
  #define Seam_GuardIdentifyTarget(selector, party_count, combatant_count, pick_vars) ((void)0)
  #define Seam_GuardMissingBattleTarget(type_index, none_val, active_battler, clear_pending, cancel_turn, actor_mode,  \
                                        is_player, actor_step, phase_mode, turns_mode, phase_step, phase_sub, ui_step) \
      ((void)0)
  #define Seam_GuardBattleEffectTarget(type_index, combatant_count, action_id, load_effect, ui_step) ((void)0)
  #define Seam_GuardFormationTarget(party_count, two_count, three_count, formation, partial_limit, full_limit, \
                                    is_blocked, next_random, none_val)                                         \
      ((void)0)
  #define Seam_GuardPartyRemove(party_size, slot_count, field_order, char_id) ((void)0)
  #define Seam_ReturnIfNull(ptr)                                              ((void)0)
  #define Seam_OnNull(ptr, action)                                            ((void)0)
  #define Seam_ReturnIfOutOfBounds(idx, limit)                                ((void)0)
  #define Seam_ReturnValueIfOutOfBounds(idx, limit, ret)                      ((void)0)
  #define Seam_OnOutOfBounds(idx, limit, action)                              ((void)0)
  #define Seam_BreakIfOutOfBounds(idx, limit)                                 ((void)0)
  #define Seam_OnZeroSpeedScale(scales, idx, limit, on_invalid)               ((void)0)
  #define Seam_OnZeroScrollSpeed(entry, scales, limit, on_invalid)            ((void)0)
  #define Seam_OnZeroEntry(values, index, limit, on_invalid)                  ((void)0)
  #define Seam_ReturnIfZeroDivisor(divisor)                                   ((void)0)
  #define Seam_ReturnIfZero(value)                                            ((void)0)
  #define Seam_OnZeroDivisor(divisor, on_zero)                                ((void)0)
  #define Seam_SafeShiftCount(shift)                                          (shift)
  #define Seam_ZeroInit(array)                                                ((void)0)
  #define Seam_CloseSelectionEffectVoice(entry_bank, retail_bank)  SsSepClose(g_SelectionEffectVoices[(retail_bank)])
  #define Seam_ReturnOverflowSlotIfOutOfBounds(index, limit, type) ((void)0)
  #define Seam_ReclaimBattleEffectSlot(effects, count, skip_mode, mode, effect_type)  ((void)0)
  #define Seam_GuardHeightSampleEdge(x, y, whole_x, whole_y, width, height)           ((void)0)
  #define Seam_GuardHeightGetEdge(x, y, whole_x, whole_y, width, height, flags_bytes) ((void)0)
  #define Seam_GuardDirCopyAndNext(dst, src, idx, limit, max_length, size_out, size_in) \
      strcpy((dst), (src));                                                             \
      (size_out) = (size_in);                                                           \
      (idx)++
  #define SYS_DISPATCH_CHECKED(table, count, idx)           ((table)[(idx)]())
  #define SYS_DISPATCH_CHECKED_1(table, count, idx, record) ((table)[(idx)]((record)))

#else

    /* ============================================================================
 * 1. Arithmetic & Packing
 * ============================================================================ */

  #define SEAM_EXPR(matching_expr, port_expr) (port_expr)
  #define SEAM_TO_COORD(n)                    ((s32)((u32)(n) << 16))
  #define SEAM_TILE1_X0(tile)                 ((tile)->x0)
  #define SEAM_TILE1_Y0(tile)                 ((tile)->y0)

SEAM_HELPER static inline u32 Seam_PackBytesLE32(u8 b0, u8 b1, u8 b2, u8 b3) {
    return (u32)b0 | ((u32)b1 << 8) | ((u32)b2 << 16) | ((u32)b3 << 24);
}

SEAM_HELPER static inline u32 Seam_SafeShopCountMaxValue(u32 zenny, s32 price, u32 stack_max) {
    if (price <= 0) {
        return stack_max;
    }
    return zenny / (u32)price;
}

SEAM_HELPER static inline s32 Seam_SafeDivI32(s32 num, s32 den) {
    if (den == 0) {
        return 0;
    }
    if (num == (-2147483647 - 1) && den == -1) {
        return (-2147483647 - 1);
    }
    return num / den;
}

SEAM_HELPER static inline u32 Seam_SafeDivU32Value(u32 num, u32 den) {
    return den != 0u ? num / den : 0u;
}

SEAM_HELPER static inline s32 Seam_SafeModI32(s32 val, s32 den) {
    if (den <= 0) {
        return 0;
    }
    return val % den;
}

SEAM_HELPER static inline s32 Seam_SafeRemI32(s32 val, s32 den) {
    if (den == 0 || (val == (-2147483647 - 1) && den == -1)) {
        return 0;
    }
    return val % den;
}

SEAM_HELPER static inline u32 Seam_SafeModU32Value(u32 val, u32 den) {
    return den != 0u ? val % den : 0u;
}

SEAM_HELPER static inline s32 Seam_ShlI32Value(s32 value, u32 shift) {
    return (s32)((u32)value << (shift & 31u));
}

SEAM_HELPER static inline int Seam_InBounds(u32 index, u32 count) {
    return index < count;
}

SEAM_HELPER static inline u32 Seam_IndexOrFallback(u32 index, u32 count, u32 fallback) {
    return Seam_InBounds(index, count) ? index : fallback;
}

SEAM_HELPER static inline u8 Seam_ReadU8(const u8* table, u32 count, u32 index, u8 fallback) {
    return table != NULL && Seam_InBounds(index, count) ? table[index] : fallback;
}

SEAM_HELPER static inline int Seam_GridInBounds(s32 x, s32 y, s32 width, s32 height) {
    return width > 0 && height > 0 && x >= 0 && y >= 0 && x < width && y < height;
}

SEAM_HELPER static inline u16 Seam_ReadMapGridCell(const u16* grid, s32 x, s32 y, s32 width, s32 height) {
    if (!Seam_GridInBounds(x, y, width, height)) {
        return 0;
    }
    return grid[y * width + x];
}

SEAM_HELPER static inline u8 Seam_GridReadU8(const u8* grid, s32 x, s32 y, s32 width, s32 height) {
    if (grid == NULL || !Seam_GridInBounds(x, y, width, height)) {
        return 0u;
    }
    return grid[y * width + x];
}

SEAM_HELPER static inline void Seam_GridWriteU8(u8* grid, s32 x, s32 y, s32 width, s32 height, u8 value) {
    if (grid == NULL || !Seam_GridInBounds(x, y, width, height)) {
        return;
    }
    grid[y * width + x] = value;
}

SEAM_HELPER static inline s16 Seam_ClampS16(s32 value, s32 min_value, s32 max_value) {
    if (value < min_value) {
        return (s16)min_value;
    }
    if (value > max_value) {
        return (s16)max_value;
    }
    return (s16)value;
}

SEAM_HELPER static inline s16 Seam_UnsignedToS16(u32 value) {
    if (value == 0xFFFFu || value == 0u) {
        return 0;
    }
    return value > 32767u ? 32767 : (s16)value;
}

SEAM_HELPER static inline u16 Seam_SubSatU16(u32 left, u32 right) {
    return right >= left ? 0u : (u16)(left - right);
}

SEAM_HELPER static inline u32 Seam_SubSatU32(u32 left, u32 right) {
    return right >= left ? 0u : (left - right);
}

SEAM_HELPER static inline u32 Seam_MulSatU32(u32 left, u32 right) {
    if (left != 0u && right > 0xFFFFFFFFu / left) {
        return 0xFFFFFFFFu;
    }
    return left * right;
}

SEAM_HELPER static inline u32 Seam_AddSatU32(u32 current, s32 delta, u32 limit) {
    u32 magnitude;

    if (delta < 0) {
        magnitude = (u32)(-(delta + 1)) + 1u;
        if (magnitude >= current) {
            return 0u;
        }
        current -= magnitude;
        return current > limit ? limit : current;
    }
    magnitude = (u32)delta;
    if (magnitude > limit || current >= limit - magnitude) {
        return limit;
    }
    return current + magnitude;
}

SEAM_HELPER static inline u32 Seam_LerpRatioU32(u32 value, u32 start, u32 end, u32 scale) {
    u32 span;
    u32 progress;
    u32 quotient;
    u32 remainder;
    u32 step_quotient;
    u32 step_remainder;
    u32 remaining;

    if (end <= start || value <= start || scale == 0u) {
        return 0u;
    }
    if (value >= end) {
        return scale;
    }
    span     = end - start;
    progress = value - start;
    if (progress <= 0xFFFFFFFFu / scale) {
        return (progress * scale) / span;
    }
    /* Exact overflow-free floor((progress * scale) / span) in pure 32-bit math
     * so 32-bit PS1 targets never pull in libgcc __udivdi3. */
    quotient       = 0u;
    remainder      = 0u;
    step_quotient  = 0u;
    step_remainder = progress;
    remaining      = scale;
    while (remaining != 0u) {
        if ((remaining & 1u) != 0u) {
            quotient += step_quotient;
            if (remainder >= span - step_remainder) {
                remainder -= span - step_remainder;
                quotient += 1u;
            } else {
                remainder += step_remainder;
            }
        }
        remaining >>= 1;
        if (remaining != 0u) {
            step_quotient <<= 1;
            if (step_remainder >= span - step_remainder) {
                step_remainder -= span - step_remainder;
                step_quotient += 1u;
            } else {
                step_remainder += step_remainder;
            }
        }
    }
    return quotient;
}

SEAM_HELPER static inline int Seam_BytesDiffer(const u8* left, const u8* right, u32 count) {
    u32 i;

    if (left == NULL || right == NULL) {
        return 0;
    }
    for (i = 0u; i < count; i++) {
        if (left[i] != right[i]) {
            return 1;
        }
    }
    return 0;
}

/* --------------------------------------------------------------------------
 * Named Facades (typed inline aliases over generic primitives)
 * -------------------------------------------------------------------------- */
SEAM_HELPER static inline int Seam_DeferDrainApply(void) {
    return 1;
}

SEAM_HELPER static inline s16 Seam_NegUnsignedToS16(u32 value) {
    return (s16)(-Seam_UnsignedToS16(value));
}

SEAM_HELPER static inline int Seam_LoopInBounds(u32 step, u32 upper, u32 count) {
    return step <= upper && Seam_InBounds(step, count);
}

SEAM_HELPER static inline u32 Seam_PartySpriteSlot(u32 index, u32 slot) {
    return Seam_IndexOrFallback(index, 3u, Seam_IndexOrFallback(slot, 3u, 0u));
}

SEAM_HELPER static inline int Seam_OrderChanged(s32 allow, const u8* previous, const u8* current, u32 count) {
    return allow != 0 && Seam_BytesDiffer(previous, current, count);
}

SEAM_HELPER static inline int Seam_IsHeightHalfCellOob(s32 x, s32 y, s32 whole_x, s32 whole_y, s32 width, s32 height) {
    if ((u16)x != (u16)y) {
        if ((u16)x != 0) {
            return whole_x + 1 >= width;
        }
        return whole_y + 1 >= height;
    }
    return whole_x + 1 >= width || whole_y + 1 >= height;
}

SEAM_HELPER static inline s32 Seam_CompareEquipByteValue(s32 battler_index, u8 gear, s32 compare_value) {
    if ((u32)(battler_index & 0xFFu) < 3u) {
        return gear != (compare_value & 0xFF);
    }
    return 1;
}

  #if PSX_ABI
    #define Seam_ActorStateWordLE32(vel_x, battlers) (*(u32*)(uptr)(vel_x))
  #else
    #define Seam_ActorStateWordLE32(vel_x, battlers)                                                  \
        Seam_PackBytesLE32((battlers)[(vel_x) + 1].header.flags, (battlers)[(vel_x) + 1].header.mode, \
                           (battlers)[(vel_x) + 1].header.step, (battlers)[(vel_x) + 1].sub_step)
  #endif
  #define Seam_EnemyBattlerIndex(slot, party_count)      ((slot) - (party_count))
  #define Seam_SafeShopCountMax(zenny, price, stack_max) Seam_SafeShopCountMaxValue((zenny), (price), (stack_max))
  #define Seam_SafeDiv(num, den)                         Seam_SafeDivI32((s32)(num), (s32)(den))
  #define Seam_SafeDivAssign(lhs, den)            \
      do {                                        \
          if ((den) != 0) {                       \
              (lhs) = Seam_SafeDiv((lhs), (den)); \
          }                                       \
      } while (0)
  #define Seam_SafeDivU32(num, den)                      Seam_SafeDivU32Value((u32)(num), (u32)(den))
  #define Seam_SafeMod(val, den)                         Seam_SafeModI32((s32)(val), (s32)(den))
  #define Seam_SafeRem(val, den)                         Seam_SafeRemI32((s32)(val), (s32)(den))
  #define Seam_SafeModU32(val, den)                      Seam_SafeModU32Value((u32)(val), (u32)(den))
  #define Seam_ShlI32(value, shift)                      Seam_ShlI32Value((s32)(value), (u32)(shift))
  #define Seam_PackedS8(bytes, byte_index)               ((s32)(s8)(bytes)[byte_index])
  #define Seam_CompareEquipByte(idx, gear, expected)     Seam_CompareEquipByteValue((idx), (gear), (expected))
  #define Seam_AddPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          if ((u32)(slot) < (u32)(count)) {                              \
              (fade)[slot].offset.r += (red);                            \
              (fade)[slot].offset.g += (green);                          \
              (fade)[slot].offset.b += (blue);                           \
          }                                                              \
      } while (0)
  #define Seam_SubPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          if ((u32)(slot) < (u32)(count)) {                              \
              (fade)[slot].offset.r -= (red);                            \
              (fade)[slot].offset.g -= (green);                          \
              (fade)[slot].offset.b -= (blue);                           \
          }                                                              \
      } while (0)

/* ============================================================================
 * 2. Pointer & Buffer Bounds
 * ============================================================================ */

enum {
    SEAM_TEXT_VAR_MAX_LENGTH   = 64,
    SEAM_TEXT_VAR_EMPTY_LENGTH = 2
};

  #if PSX_ABI
    #define Seam_TextVarCursor(base, slot, slots, shift) (((u8*)(base) - 1) + ((slot) << (shift)))
  #else
SEAM_HELPER static inline u8* Seam_TextVarCursor(u8* base, u32 slot, u32 slots, u32 shift) {
    static u8 zero_slot[SEAM_TEXT_VAR_EMPTY_LENGTH + SEAM_TEXT_VAR_MAX_LENGTH];
    static u8 empty_slot[SEAM_TEXT_VAR_EMPTY_LENGTH];
    u32       len = 1u << shift;
    u32       i;

    if (slot >= slots || len > (u32)SEAM_TEXT_VAR_MAX_LENGTH) {
        return empty_slot;
    }
    if (slot == 0u) {
        for (i = 0; i < len; i++) {
            zero_slot[1u + i] = base[i];
        }
        zero_slot[1u + len] = 0;
        return zero_slot;
    }
    return base + (slot << shift) - 1;
}
  #endif

SEAM_HELPER static inline void Seam_ZeroBytesAndEnd(u8* bytes, u32 count, s8* end) {
    u32 i;

    for (i = 0; i < count; i++) {
        bytes[i] = 0;
    }
    *end = 0;
}

SEAM_HELPER static inline void Seam_ClampU8Value(u8* value, u8 max_value) {
    if (*value > max_value) {
        *value = max_value;
    }
}

SEAM_HELPER static inline s32 Seam_ClampPartyActorSlot(s32 slot, s32 count) {
    return (s32)Seam_IndexOrFallback((u32)slot, (u32)count, 0u);
}

SEAM_HELPER static inline s32 Seam_ClampTurnRampSlot(s32 slot, s32 count) {
    return (s32)Seam_IndexOrFallback((u32)slot, (u32)count, (u32)(count - 1));
}

SEAM_HELPER static inline u32 Seam_ClampTurnRampSlotU32(u32 slot, u32 count) {
    return Seam_IndexOrFallback(slot, count, count - 1u);
}

  #define Seam_ClearHighLowGuesses(i, ptr, guesses, count, end) Seam_ZeroBytesAndEnd((guesses), (count), (end))
  #define Seam_ClampU8(value, max_value)                        Seam_ClampU8Value((value), (max_value))
  #define Seam_PartyActorSlot(slot, count)                      Seam_ClampPartyActorSlot((slot), (count))
  #define Seam_TurnRampSlot(slot, count)                        Seam_ClampTurnRampSlot((slot), (count))
  #define Seam_TurnRampSlotU32(slot, count)                     Seam_ClampTurnRampSlotU32((slot), (count))
  #define Seam_ActorSlotValid(slot, count)                      Seam_InBounds((slot), (count))
  #define Seam_WorldMapRegionIndex(idx, count)                  Seam_IndexOrFallback((idx), (count), 0u)
  #define Seam_MapGridCell(grid, x, y, width, height) Seam_ReadMapGridCell((grid), (x), (y), (width), (height))

/* ============================================================================
 * 3. Control-Flow Safety Guards
 * ============================================================================ */

SEAM_HELPER static inline int Seam_CheckZeroProjectionDepth(s32 vz, s16* out_xy) {
    if (vz != 0) {
        return 0;
    }
    out_xy[0] = 0;
    out_xy[1] = 0;
    return 1;
}

SEAM_HELPER static inline int Seam_CheckZeroMoveTimer(u8 timer, s32* vel_z) {
    if (timer != 0) {
        return 0;
    }
    *vel_z = 0;
    return 1;
}

SEAM_HELPER static inline int Seam_CheckNullExamineRecord(const void* record, u8* direction, u8 saved_dir) {
    if (record != NULL) {
        return 0;
    }
    *direction = saved_dir;
    return 1;
}

SEAM_HELPER static inline int Seam_CheckNullExamineAction(const void* record, s32 msg_id, u8* request, u8 req_val,
                                                          u8* step, s32 set_step, void (*request_message)(s32)) {
    if (record != NULL) {
        return 0;
    }
    request_message(msg_id);
    *request = req_val;
    if (set_step >= 0) {
        *step = (u8)set_step;
    } else {
        *step += 1;
    }
    return 1;
}

SEAM_HELPER static inline int Seam_ResetInvalidFadeStep(u32 step, u32 limit, u8 fade_slot, u32 fade_count,
                                                        int matches_owner, void (*free_fade)(u8), u8* flags,
                                                        u8 clear_mask, u8* mode, u8 saved_mode, u8* step_out,
                                                        u8 reset_step) {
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

SEAM_HELPER static inline int Seam_CheckInvalidIdentifyTarget(u8 selector, u8 party_count, u8 combatant_count,
                                                              u8* pick_vars) {
    if (selector >= party_count && selector < combatant_count) {
        return 0;
    }
    *pick_vars = 0;
    return 1;
}

SEAM_HELPER static inline int Seam_CancelMissingBattleTarget(u8 type_index, u8 none_val, u8 active_battler,
                                                             void (*clear_pending)(u32), void (*cancel_turn)(u8),
                                                             u8* actor_mode, int is_player, u8* actor_step,
                                                             u8* phase_mode, u8 turns_mode, u8* phase_step,
                                                             u8* phase_sub, u8* ui_step) {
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

SEAM_HELPER static inline int Seam_RunBattleEffectTarget(u8 type_index, u8 combatant_count, s32 action_id,
                                                         void (*load_effect)(s32), u8* ui_step) {
    if (type_index < combatant_count) {
        return 0;
    }
    load_effect(action_id);
    *ui_step += 1;
    return 1;
}

SEAM_HELPER static inline s32 Seam_TryFallbackFormationTarget(u8 party_count, u8 two_count, u8 three_count,
                                                              u8 formation, u8 partial_limit, u8 full_limit,
                                                              u8 (*is_blocked)(u32), int (*next_random)(void),
                                                              u8 none_val) {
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

SEAM_HELPER static inline int Seam_IsPartyMemberMissing(s32 party_size, s32 slot_count, const u8* field_order,
                                                        u32 char_id) {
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

  #define Seam_ReturnIfZeroDepth(vz, out_xy)                   \
      do {                                                     \
          if (Seam_CheckZeroProjectionDepth((vz), (out_xy))) { \
              return;                                          \
          }                                                    \
      } while (0)

  #define Seam_ReturnIfZeroMoveTimer(timer, vel_z)         \
      do {                                                 \
          if (Seam_CheckZeroMoveTimer((timer), (vel_z))) { \
              return 0;                                    \
          }                                                \
      } while (0)

  #define Seam_ReturnIfNullExamine(record, direction, saved_dir)                 \
      do {                                                                       \
          if (Seam_CheckNullExamineRecord((record), (direction), (saved_dir))) { \
              return 0;                                                          \
          }                                                                      \
      } while (0)

  #define Seam_GuardNullExamineAction(record, msg_id, request, req_val, step, set_step, request_message) \
      do {                                                                                               \
          if (Seam_CheckNullExamineAction((record), (msg_id), (request), (req_val), (step), (set_step),  \
                                          (request_message))) {                                          \
              return;                                                                                    \
          }                                                                                              \
      } while (0)

  #define Seam_GuardFadeStep(step, limit, fade_slot, fade_count, matches_owner, free_fade, flags, mask, mode,     \
                             saved_mode, step_out, reset_step)                                                    \
      do {                                                                                                        \
          if (Seam_ResetInvalidFadeStep((step), (limit), (fade_slot), (fade_count), (matches_owner), (free_fade), \
                                        (flags), (mask), (mode), (saved_mode), (step_out), (reset_step))) {       \
              return;                                                                                             \
          }                                                                                                       \
      } while (0)

  #define Seam_GuardIdentifyTarget(selector, party_count, combatant_count, pick_vars)                       \
      do {                                                                                                  \
          if (Seam_CheckInvalidIdentifyTarget((selector), (party_count), (combatant_count), (pick_vars))) { \
              return;                                                                                       \
          }                                                                                                 \
      } while (0)

  #define Seam_GuardMissingBattleTarget(type_index, none_val, active_battler, clear_pending, cancel_turn, actor_mode,  \
                                        is_player, actor_step, phase_mode, turns_mode, phase_step, phase_sub, ui_step) \
      do {                                                                                                             \
          if (Seam_CancelMissingBattleTarget((type_index), (none_val), (active_battler), (clear_pending),              \
                                             (cancel_turn), (actor_mode), (is_player), (actor_step), (phase_mode),     \
                                             (turns_mode), (phase_step), (phase_sub), (ui_step))) {                    \
              return;                                                                                                  \
          }                                                                                                            \
      } while (0)

  #define Seam_GuardBattleEffectTarget(type_index, combatant_count, action_id, load_effect, ui_step)                \
      do {                                                                                                          \
          if (Seam_RunBattleEffectTarget((type_index), (combatant_count), (action_id), (load_effect), (ui_step))) { \
              return;                                                                                               \
          }                                                                                                         \
      } while (0)

  #define Seam_GuardFormationTarget(party_count, two_count, three_count, formation, partial_limit, full_limit,         \
                                    is_blocked, next_random, none_val)                                                 \
      do {                                                                                                             \
          s32 fallback_target_ =                                                                                       \
              Seam_TryFallbackFormationTarget((party_count), (two_count), (three_count), (formation), (partial_limit), \
                                              (full_limit), (is_blocked), (next_random), (none_val));                  \
          if (fallback_target_ >= 0) {                                                                                 \
              return (u8)fallback_target_;                                                                             \
          }                                                                                                            \
      } while (0)

SEAM_HELPER static inline void Seam_CopyCardDirEntry(char* dst, const char* src, u32 max_length) {
    u32 i;

    if (max_length == 0u) {
        return;
    }
    for (i = 0u; i + 1u < max_length && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
}

  #define Seam_GuardPartyRemove(party_size, slot_count, field_order, char_id)                    \
      do {                                                                                       \
          if (Seam_IsPartyMemberMissing((party_size), (slot_count), (field_order), (char_id))) { \
              return;                                                                            \
          }                                                                                      \
      } while (0)

  #define Seam_ReturnIfNull(ptr) \
      do {                       \
          if ((ptr) == NULL) {   \
              return;            \
          }                      \
      } while (0)

  #define Seam_OnNull(ptr, action) \
      do {                         \
          if ((ptr) == NULL) {     \
              action;              \
          }                        \
      } while (0)

  #define Seam_ReturnIfOutOfBounds(idx, limit)  \
      do {                                      \
          if (!Seam_InBounds((idx), (limit))) { \
              return;                           \
          }                                     \
      } while (0)

  #define Seam_ReturnValueIfOutOfBounds(idx, limit, ret) \
      do {                                               \
          if (!Seam_InBounds((idx), (limit))) {          \
              return (ret);                              \
          }                                              \
      } while (0)

  #define Seam_OnOutOfBounds(idx, limit, action) \
      do {                                       \
          if (!Seam_InBounds((idx), (limit))) {  \
              action;                            \
          }                                      \
      } while (0)

  #define Seam_BreakIfOutOfBounds(idx, limit) \
      if (!Seam_InBounds((idx), (limit))) {   \
          break;                              \
      } else                                  \
          (void)0

  #define Seam_OnZeroSpeedScale(scales, idx, limit, on_invalid)         \
      do {                                                              \
          if (!Seam_InBounds((idx), (limit)) || (scales)[(idx)] == 0) { \
              on_invalid;                                               \
          }                                                             \
      } while (0)

  #define Seam_OnZeroScrollSpeed(entry, scales, limit, on_invalid)                  \
      do {                                                                          \
          u8 scroll_mode = ((const u8*)(entry))[4];                                 \
          if (!Seam_InBounds(scroll_mode, (limit)) || (scales)[scroll_mode] == 0) { \
              on_invalid;                                                           \
          }                                                                         \
      } while (0)

  #define Seam_OnZeroEntry(values, index, limit, on_invalid)                \
      do {                                                                  \
          if (!Seam_InBounds((index), (limit)) || (values)[(index)] == 0) { \
              on_invalid;                                                   \
          }                                                                 \
      } while (0)

  #define Seam_ReturnIfZeroDivisor(divisor) \
      do {                                  \
          if ((divisor) == 0) {             \
              return;                       \
          }                                 \
      } while (0)

  #define Seam_ReturnIfZero(value) \
      do {                         \
          if ((value) == 0) {      \
              return;              \
          }                        \
      } while (0)

  #define Seam_OnZeroDivisor(divisor, on_zero) \
      do {                                     \
          if ((divisor) == 0) {                \
              on_zero;                         \
          }                                    \
      } while (0)

  #define Seam_SafeShiftCount(shift) ((u32)(shift) & 31u)

  #define Seam_ZeroInit(array)                                                   \
      do {                                                                       \
          u32 zero_index;                                                        \
          for (zero_index = 0u; zero_index < (u32)sizeof(array); zero_index++) { \
              ((u8*)(array))[zero_index] = 0u;                                   \
          }                                                                      \
      } while (0)

  #define Seam_CloseSelectionEffectVoice(entry_bank, retail_bank) SsSepClose(g_SelectionEffectVoices[(entry_bank)])

  #define Seam_ReturnOverflowSlotIfOutOfBounds(index, limit, type) \
      do {                                                         \
          static type overflow_slot;                               \
          if (!Seam_InBounds((index), (limit))) {                  \
              return &overflow_slot;                               \
          }                                                        \
      } while (0)

  #define Seam_ReclaimBattleEffectSlot(effects, count, skip_mode, mode, effect_type) \
      do {                                                                           \
          u8 reclaim_slot;                                                           \
          for (reclaim_slot = 0u; reclaim_slot < (count); reclaim_slot++) {          \
              if ((effects)[reclaim_slot].slot_mode != (skip_mode)) {                \
                  (effects)[reclaim_slot].header.flags = 1u;                         \
                  (effects)[reclaim_slot].slot_mode    = (mode);                     \
                  (effects)[reclaim_slot].effect_type  = (effect_type);              \
                  return reclaim_slot;                                               \
              }                                                                      \
          }                                                                          \
      } while (0)

  #define Seam_GuardHeightSampleEdge(x, y, whole_x, whole_y, width, height)                  \
      do {                                                                                   \
          if (Seam_IsHeightHalfCellOob((x), (y), (whole_x), (whole_y), (width), (height))) { \
              return 0;                                                                      \
          }                                                                                  \
      } while (0)

  #define Seam_GuardHeightGetEdge(x, y, whole_x, whole_y, width, height, flags_bytes)        \
      do {                                                                                   \
          if (Seam_IsHeightHalfCellOob((x), (y), (whole_x), (whole_y), (width), (height))) { \
              (flags_bytes)[0] = 0;                                                          \
              return 0;                                                                      \
          }                                                                                  \
      } while (0)

  #define Seam_GuardDirCopyAndNext(dst, src, idx, limit, max_length, size_out, size_in) \
      do {                                                                              \
          if ((u32)(idx) < (u32)(limit)) {                                              \
              Seam_CopyCardDirEntry((dst), (src), (u32)(max_length));                   \
              (size_out) = (size_in);                                                   \
              (idx)++;                                                                  \
          }                                                                             \
      } while (0)
  #define SYS_DISPATCH_CHECKED(table, count, idx)                                            \
      do {                                                                                   \
          u32 dispatch_index_ = (u32)(idx);                                                  \
          if (Seam_InBounds(dispatch_index_, (count)) && (table)[dispatch_index_] != NULL) { \
              (table)[dispatch_index_]();                                                    \
          }                                                                                  \
      } while (0)
  #define SYS_DISPATCH_CHECKED_1(table, count, idx, record)                                  \
      do {                                                                                   \
          u32 dispatch_index_ = (u32)(idx);                                                  \
          if (Seam_InBounds(dispatch_index_, (count)) && (table)[dispatch_index_] != NULL) { \
              (table)[dispatch_index_]((record));                                            \
          }                                                                                  \
      } while (0)

#endif

#endif
