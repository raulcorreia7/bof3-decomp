#ifndef PLATFORM_PORT_H
#define PLATFORM_PORT_H

#include "platform/bounds.h"
#include "platform/safe_math.h"
#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/*
 * Forwarding umbrella for portability and safety seams.
 *
 * New code should include "common/safe_math.h" and "common/bounds.h" directly.
 * Under MATCHING=1 every seam expands to the exact retail expression or no-op
 * so GCC 2.7.2 emits byte-identical PS1 machine code.
 */
#if MATCHING

  #ifndef HOOK_PROTO
    #define HOOK_PROTO(decl) ()
  #endif
  #ifndef HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS
    #define HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS , s32 stale_a2, s32 stale_a3
  #endif
  #ifndef HOOK_ROCK_CELL_BLOCKED_Y
    #define HOOK_ROCK_CELL_BLOCKED_Y(y, stale_a3)                                              \
        (((stale_a3) &= HALF_MASK), ((stale_a3) |= (u16)(y) << 16), ((stale_a3) & 0xFFFF0000))
  #endif
  #ifndef HOOK_ROCK_CELL_EMPTY
    #define HOOK_ROCK_CELL_EMPTY(ix, iy) (AREA_MAP_GRID_ROW(iy)[ix] == 0)
  #endif

  /* --------------------------------------------------------------------------
   * 1. Arithmetic & Packing
   * -------------------------------------------------------------------------- */
  #define PORT_EXPR(matching_expr, port_expr)            (matching_expr)
  #define PORT_TO_COORD(n)                               ((n) << 16)
  #define PORT_TILE1_X0(tile)                            (*(s16*)&((u8*)(tile))[0x8])
  #define PORT_TILE1_Y0(tile)                            (*(s16*)&((u8*)(tile))[0xA])
  #define Port_ActorStateWordLE32(vel_x, battlers)       (*(u32*)(uptr)(vel_x))
  #define Port_EnemyBattlerIndex(slot, party_count)      (slot)
  #define Port_SafeShopCountMax(zenny, price, stack_max) ((zenny) / (u32)(price))
  #define Port_SafeDiv(num, den)                         DivSafe(num, den)
  #define Port_SafeDivAssign(lhs, den)                   ((lhs) /= (den))
  #define Port_SafeDivU32(num, den)                      DivSafeU32(num, den)
  #define Port_SafeMod(val, den)                         ModSafe(val, den)
  #define Port_SafeRem(val, den)                         RemSafe(val, den)
  #define Port_SafeModU32(val, den)                      ((val) % (den))
  #define Port_ShlI32(value, shift)                      Shl32(value, shift)
  #define Port_Offset32(base, i)                         (((u32*)(base))[i])
  #define Port_Offset16(base, i)                         (((u16*)(base))[i])
  #define Port_ReadLE16(ptr)                             (*(u16*)(ptr))
  #define Port_ReadS16(ptr)                              (*(s16*)(ptr))
  #define Port_WriteLE16(ptr, value)                     (*(u16*)(ptr) = (u16)(value))
  #define Port_ReadLE32(ptr)                             (*(u32*)(ptr))
  #define Port_ReadS32(ptr)                              (*(s32*)(ptr))
  #define Port_WriteLE32(ptr, value)                     (*(s32*)(ptr) = (s32)(value))
  #define Port_ReadVolatileLow16(ptr)                    (*(volatile u16*)(ptr))
  #define Port_WriteVolatileLow16(ptr, value)            (*(u16*)(ptr) = (u16)(value))
  #define Port_WriteVolatileS32(ptr, value)              (*(s32*)(void*)(ptr) = (s32)(value))
  #define Port_S32Lvalue(var)                            (*(s32*)&(var))
  #define Port_PackedS8(bytes, byte_index)               ((*(s32*)(bytes) << ((3 - (byte_index)) * 8)) >> 24)
  #define Port_PackedS8Top(bytes)                        (*(s32*)(bytes) >> 0x18)
  #define Port_CompareEquipByte(idx, gear, expected)     0
  #define Port_AddPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          (fade)[slot].offset.r += (red);                                \
          (fade)[slot].offset.g += (green);                              \
          (fade)[slot].offset.b += (blue);                               \
      } while (0)
  #define Port_SubPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          (fade)[slot].offset.r -= (red);                                \
          (fade)[slot].offset.g -= (green);                              \
          (fade)[slot].offset.b -= (blue);                               \
      } while (0)

  /* --------------------------------------------------------------------------
   * 2. Pointer & Buffer Bounds
   * -------------------------------------------------------------------------- */
  #define Port_TextVarCursor(base, slot, slots, shift) (((u8*)(base) - 1) + ((slot) << (shift)))
  #define Port_ClearHighLowGuesses(i, ptr, guesses, count, end) \
      do {                                                      \
          (i)   = (count) - 1;                                  \
          (ptr) = (end);                                        \
          do {                                                  \
              *(ptr) = 0;                                       \
              (i) -= 1;                                         \
              (ptr) -= 1;                                       \
          } while ((i) >= 0);                                   \
      } while (0)
  #define Port_ClampU8(value, max_value)                         ((void)0)
  #define Port_ClampPanelQuadCount(count, cursor, base, cap)     (count)
  #define Port_InBounds(index, count)                            InBounds(index, count)
  #define Port_IndexOrFallback(index, count, fallback)           SafeIndex(index, count, fallback)
  #define Port_ReadU8(table, count, index, fallback)             ReadU8(table, count, index, fallback)
  #define Port_GridInBounds(x, y, width, height)                 GridInBounds(x, y, width, height)
  #define Port_GridReadU8(grid, x, y, width, height)             GridReadU8(grid, x, y, width, height)
  #define Port_GridWriteU8(grid, x, y, width, height, value)     GridWriteU8(grid, x, y, width, height, value)
  #define Port_ClampS16(value, min_value, max_value)             ClampS16(value, min_value, max_value)
  #define Port_UnsignedToS16(value)                              (value)
  #define Port_SubSatU16(left, right)                            SubSatU16(left, right)
  #define Port_SubSatU32(left, right)                            SubSatU32(left, right)
  #define Port_MulSatU32(left, right)                            MulSatU32(left, right)
  #define Port_AddSatU32(current, delta, limit)                  AddSatU32(current, delta, limit)
  #define Port_LerpRatioU32(value, start, end, scale)            LerpRatioU32(value, start, end, scale)
  #define Port_BytesDiffer(left, right, count)                   0
  #define Port_DeferDrainApply()                                 0
  #define Port_NegUnsignedToS16(value)                           (-(value))
  #define Port_LoopInBounds(step, upper, count)                  ((step) <= (upper))
  #define Port_PartySpriteSlot(index, slot)                      (index)
  #define Port_OrderChanged(allow, previous, current, count)     0
  #define Port_PartyActorSlot(slot, count)                       slot
  #define Port_TurnRampSlot(slot, count)                         slot
  #define Port_TurnRampSlotU32(slot, count)                      slot
  #define Port_ActorSlotValid(slot, count)                       1
  #define Port_WorldMapRegionIndex(idx, count)                   (idx)
  #define Port_MapGridCell(grid, x, y, width, height)            ((grid) + (y) * (width))[x]

  /* --------------------------------------------------------------------------
   * 3. Control-Flow Safety Guards
   * -------------------------------------------------------------------------- */
  #define Port_ReturnIfZeroDepth(vz, out_xy)                     ((void)0)
  #define Port_ReturnIfZeroMoveTimer(timer, vel_z)               ((void)0)
  #define Port_ReturnIfNullExamine(record, direction, saved_dir) ((void)0)
  #define Port_GuardNullExamineAction(record, msg_id, request, req_val, step, set_step, request_message) ((void)0)
  #define Port_GuardFadeStep(step, limit, fade_slot, fade_count, matches_owner, free_fade, flags, mask, mode, \
                             saved_mode, step_out, reset_step)                                                \
      ((void)0)
  #define Port_GuardIdentifyTarget(selector, party_count, combatant_count, pick_vars) ((void)0)
  #define Port_GuardMissingBattleTarget(type_index, none_val, active_battler, clear_pending, cancel_turn, actor_mode,  \
                                        is_player, actor_step, phase_mode, turns_mode, phase_step, phase_sub, ui_step) \
      ((void)0)
  #define Port_GuardBattleEffectTarget(type_index, combatant_count, action_id, load_effect, ui_step) ((void)0)
  #define Port_GuardFormationTarget(party_count, two_count, three_count, formation, partial_limit, full_limit, \
                                    is_blocked, next_random, none_val)                                         \
      ((void)0)
  #define Port_GuardPartyRemove(party_size, slot_count, field_order, char_id) ((void)0)
  #define Port_ReturnIfNull(ptr)                                              ReturnIfNull(ptr)
  #define Port_OnNull(ptr, action)                                            ((void)0)
  #define Port_ReturnIfOutOfBounds(idx, limit)                                ReturnIfOob(idx, limit)
  #define Port_ReturnValueIfOutOfBounds(idx, limit, ret)                      ReturnValueIfOob(idx, limit, ret)
  #define Port_OnOutOfBounds(idx, limit, action)                              ((void)0)
  #define Port_BreakIfOutOfBounds(idx, limit)                                 BreakIfOob(idx, limit)
  #define Port_OnZeroSpeedScale(scales, idx, limit, on_invalid)               ((void)0)
  #define Port_OnZeroScrollSpeed(entry, scales, limit, on_invalid)            ((void)0)
  #define Port_OnZeroEntry(values, index, limit, on_invalid)                  ((void)0)
  #define Port_ReturnIfZeroDivisor(divisor)                                   ReturnIfZero(divisor)
  #define Port_ReturnIfZero(value)                                            ReturnIfZero(value)
  #define Port_OnZeroDivisor(divisor, on_zero)                                ((void)0)
  #define Port_SafeShiftCount(shift)                                          ShiftMask(shift)
  #define Port_ZeroInit(array)                                                ((void)0)
  #define Port_LoadRecord(type, dst, src)                                     ((dst) = *(type*)(src))
  #define Port_ZeroBytes(dst, bytes)                                          ((void)0)
  #define Port_SetDefaultU16(dst, value)                                      ((void)0)
  #define Port_ClearMaskIf(flags, mask, cond)                                 ((void)0)
  #define Port_SyncByteIfValid(dst, value, invalid, limit)                    ((void)0)
  #define Port_ClampS32(value, min_value, max_value)                          (value)
  #define Port_DecByteTimer(count)                                            (*(count) - 1)
  #define Port_CloseSelectionEffectVoice(entry_bank, retail_bank)  SsSepClose(g_SelectionEffectVoices[(retail_bank)])
  #define Port_ReturnOverflowSlotIfOutOfBounds(index, limit, type) ((void)0)
  #define Port_ReclaimBattleEffectSlot(effects, count, skip_mode, mode, effect_type)  ((void)0)
  #define Port_GuardHeightSampleEdge(x, y, whole_x, whole_y, width, height)           ((void)0)
  #define Port_GuardHeightGetEdge(x, y, whole_x, whole_y, width, height, flags_bytes) ((void)0)
  #define Port_GuardDirCopyAndNext(dst, src, idx, limit, max_length, size_out, size_in) \
      strcpy((dst), (src));                                                             \
      (size_out) = (size_in);                                                           \
      (idx)++
  #define SYS_DISPATCH_CHECKED(table, count, idx)           ((table)[(idx)]())
  #define SYS_DISPATCH_CHECKED_1(table, count, idx, record) ((table)[(idx)]((record)))
  #define PORT_DEFINE_CALLBACK_ACCESSOR(ret_type, name, args, target)

#else

  #define PORT_EXPR(matching_expr, port_expr) (port_expr)
  #define PORT_TO_COORD(n)                    ((s32)((u32)(n) << 16))
  #define PORT_TILE1_X0(tile)                 ((tile)->x0)
  #define PORT_TILE1_Y0(tile)                 ((tile)->y0)

PORT_HELPER static inline u32 Port_PackBytesLE32(u8 b0, u8 b1, u8 b2, u8 b3) {
    return (u32)b0 | ((u32)b1 << 8) | ((u32)b2 << 16) | ((u32)b3 << 24);
}

PORT_HELPER static inline u16 Port_ReadLE16(const void* ptr) {
    const u8* bytes = (const u8*)ptr;

    return (u16)((u16)bytes[0] | ((u16)bytes[1] << 8));
}

PORT_HELPER static inline s16 Port_ReadS16(const void* ptr) {
    return (s16)Port_ReadLE16(ptr);
}

PORT_HELPER static inline void Port_WriteLE16(void* ptr, u16 value) {
    u8* bytes = (u8*)ptr;

    bytes[0] = (u8)(value & 0xFFu);
    bytes[1] = (u8)((value >> 8) & 0xFFu);
}

PORT_HELPER static inline u32 Port_ReadLE32(const void* ptr) {
    const u8* bytes = (const u8*)ptr;

    return Port_PackBytesLE32(bytes[0], bytes[1], bytes[2], bytes[3]);
}

PORT_HELPER static inline s32 Port_ReadS32(const void* ptr) {
    return (s32)Port_ReadLE32(ptr);
}

/* Sprite records select byte offsets from packed word and halfword directories. */
PORT_HELPER static inline u32 Port_Offset32(const u8* base, u32 index) {
    return Port_ReadLE32(base + index * sizeof(u32));
}

PORT_HELPER static inline u16 Port_Offset16(const u8* base, u32 index) {
    return Port_ReadLE16(base + index * sizeof(u16));
}

PORT_HELPER static inline u16 Port_ReadIndexedU16(const void* base, u32 count, u32 index, u32 stride) {
    if (base == NULL || index >= count) {
        return 0u;
    }
    return Port_ReadLE16((const u8*)base + (size_t)index * (size_t)stride);
}

PORT_HELPER static inline void Port_WriteLE32(void* ptr, s32 value) {
    u8* bytes = (u8*)ptr;
    u32 bits  = (u32)value;

    bytes[0] = (u8)(bits & 0xFFu);
    bytes[1] = (u8)((bits >> 8) & 0xFFu);
    bytes[2] = (u8)((bits >> 16) & 0xFFu);
    bytes[3] = (u8)((bits >> 24) & 0xFFu);
}

PORT_HELPER static inline u16 Port_ReadVolatileLow16(const volatile s32* ptr) {
    return (u16)((u32)(*ptr) & 0xFFFFu);
}

PORT_HELPER static inline void Port_WriteVolatileLow16(volatile s32* ptr, u16 value) {
    *ptr = (s32)(((u32)(*ptr) & ~0xFFFFu) | (u32)value);
}

PORT_HELPER static inline void Port_WriteVolatileS32(volatile s32* ptr, s32 value) {
    *ptr = value;
}

  #define Port_S32Lvalue(var)                 (var)
  #define Port_PackedS8Top(bytes)             ((s32)(s8)(bytes)[3])

PORT_HELPER static inline u32 Port_SafeShopCountMaxValue(u32 zenny, s32 price, u32 stack_max) {
    return price <= 0 ? stack_max : zenny / (u32)price;
}

PORT_HELPER static inline u16 Port_ReadMapGridCell(const u16* grid, s32 x, s32 y, s32 width, s32 height) {
    return grid != NULL && GridInBounds(x, y, width, height) ? grid[(size_t)y * (size_t)width + (size_t)x] : 0u;
}

PORT_HELPER static inline s16 Port_UnsignedToS16(u32 value) {
    if (value == U16_MAX || value == 0u) {
        return 0;
    }
    return (s16)MinU32(value, (u32)S16_MAX);
}

PORT_HELPER static inline int Port_BytesDiffer(const u8* left, const u8* right, u32 count) {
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

PORT_HELPER static inline int Port_DeferDrainApply(void) {
    return 1;
}

PORT_HELPER static inline s16 Port_NegUnsignedToS16(u32 value) {
    return (s16)(-Port_UnsignedToS16(value));
}

PORT_HELPER static inline int Port_LoopInBounds(u32 step, u32 upper, u32 count) {
    return step <= upper && InBounds(step, count);
}

PORT_HELPER static inline u32 Port_PartySpriteSlot(u32 index, u32 slot) {
    return SafeIndex(index, 3u, SafeIndex(slot, 3u, 0u));
}

PORT_HELPER static inline int Port_OrderChanged(s32 allow, const u8* previous, const u8* current, u32 count) {
    return allow != 0 && Port_BytesDiffer(previous, current, count);
}

PORT_HELPER static inline int Port_IsHeightHalfCellOob(s32 x, s32 y, s32 whole_x, s32 whole_y, s32 width, s32 height) {
    if ((u16)x != (u16)y) {
        return ((u16)x != 0) ? (whole_x + 1 >= width) : (whole_y + 1 >= height);
    }
    return whole_x + 1 >= width || whole_y + 1 >= height;
}

PORT_HELPER static inline s32 Port_CompareEquipByteValue(s32 battler_index, u8 gear, s32 compare_value) {
    return ((u32)(battler_index & 0xFFu) < 3u) ? (gear != (compare_value & 0xFF)) : 1;
}

  #if PSX_ABI
    #define Port_ActorStateWordLE32(vel_x, battlers) (*(u32*)(uptr)(vel_x))
  #else
    #define Port_ActorStateWordLE32(vel_x, battlers)                                                  \
        Port_PackBytesLE32((battlers)[(vel_x) + 1].header.flags, (battlers)[(vel_x) + 1].header.mode, \
                           (battlers)[(vel_x) + 1].header.step, (battlers)[(vel_x) + 1].sub_step)
  #endif
  #define Port_EnemyBattlerIndex(slot, party_count)      ((slot) - (party_count))
  #define Port_SafeShopCountMax(zenny, price, stack_max) Port_SafeShopCountMaxValue((zenny), (price), (stack_max))
  #define Port_SafeDiv(num, den)                         DivSafe((s32)(num), (s32)(den))
  #define Port_SafeDivAssign(lhs, den)            \
      do {                                        \
          s32 port_den__ = (s32)(den);            \
          if (port_den__ != 0) {                  \
              (lhs) = DivSafe((lhs), port_den__); \
          }                                       \
      } while (0)
  #define Port_SafeDivU32(num, den) DivSafeU32((u32)(num), (u32)(den))
  #define Port_SafeMod(val, den)    ModSafe((s32)(val), (s32)(den))
  #define Port_SafeRem(val, den)    RemSafe((s32)(val), (s32)(den))
  #ifndef HOOK_PROTO
    #define HOOK_PROTO(decl) decl
  #endif
  #ifndef HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS
    #define HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS
  #endif
  #ifndef HOOK_ROCK_CELL_BLOCKED_Y
    #define HOOK_ROCK_CELL_BLOCKED_Y(y, stale_a3) ((s32)((u32)(u16)(y) << 16))
  #endif
  #ifndef HOOK_ROCK_CELL_EMPTY
    #define HOOK_ROCK_CELL_EMPTY(ix, iy)                                                                    \
        (Port_MapGridCell(AREA_MAP_GRID, (ix), (iy), AREA_MAP_BUNDLE->width, AREA_MAP_BUNDLE->height) == 0)
  #endif

  #define Port_SafeModU32(val, den)                  ModSafeU32((u32)(val), (u32)(den))
  #define Port_ShlI32(value, shift)                  Shl32((s32)(value), (u32)(shift))
  #define Port_PackedS8(bytes, byte_index)           ((s32)(s8)(bytes)[byte_index])
  #define Port_CompareEquipByte(idx, gear, expected) Port_CompareEquipByteValue((idx), (gear), (expected))
  #define Port_AddPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          u32 port_slot__ = (u32)(slot);                                 \
          if (port_slot__ < (u32)(count)) {                              \
              (fade)[port_slot__].offset.r += (red);                     \
              (fade)[port_slot__].offset.g += (green);                   \
              (fade)[port_slot__].offset.b += (blue);                    \
          }                                                              \
      } while (0)
  #define Port_SubPaletteFadeOffset(fade, slot, count, red, green, blue) \
      do {                                                               \
          u32 port_slot__ = (u32)(slot);                                 \
          if (port_slot__ < (u32)(count)) {                              \
              (fade)[port_slot__].offset.r -= (red);                     \
              (fade)[port_slot__].offset.g -= (green);                   \
              (fade)[port_slot__].offset.b -= (blue);                    \
          }                                                              \
      } while (0)

enum {
    PORT_TEXT_VAR_MAX_LENGTH   = 64,
    PORT_TEXT_VAR_EMPTY_LENGTH = 2
};

  #if PSX_ABI
    #define Port_TextVarCursor(base, slot, slots, shift) (((u8*)(base) - 1) + ((slot) << (shift)))
  #else
PORT_HELPER static inline u8* Port_TextVarCursor(u8* base, u32 slot, u32 slots, u32 shift) {
    static u8 zero_slot[PORT_TEXT_VAR_EMPTY_LENGTH + PORT_TEXT_VAR_MAX_LENGTH];
    static u8 empty_slot[PORT_TEXT_VAR_EMPTY_LENGTH];
    u32       len;
    u32       i;

    if (base == NULL || shift > SHIFT_MASK_32 || slot >= slots) {
        return empty_slot;
    }
    len = 1u << shift;
    if (len > (u32)PORT_TEXT_VAR_MAX_LENGTH) {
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

PORT_HELPER static inline void Port_ZeroBytesAndEnd(u8* bytes, u32 count, s8* end) {
    u32 i;

    for (i = 0; i < count; i++) {
        bytes[i] = 0;
    }
    *end = 0;
}

PORT_HELPER static inline void Port_ClampU8Value(u8* value, u8 max_value) {
    *value = ClampU8((s32)*value, 0u, max_value);
}

PORT_HELPER static inline s32 Port_ClampPartyActorSlot(s32 slot, s32 count) {
    return (s32)SafeIndex((u32)slot, (u32)count, 0u);
}

PORT_HELPER static inline s32 Port_ClampTurnRampSlot(s32 slot, s32 count) {
    return (s32)SafeIndex((u32)slot, (u32)count, (u32)(count - 1));
}

PORT_HELPER static inline u32 Port_ClampTurnRampSlotU32(u32 slot, u32 count) {
    return SafeIndex(slot, count, count - 1u);
}

  #define Port_ClearHighLowGuesses(i, ptr, guesses, count, end) Port_ZeroBytesAndEnd((guesses), (count), (end))
  #define Port_ClampU8(value, max_value)                        Port_ClampU8Value((value), (max_value))
  #define Port_InBounds(index, count)                           InBounds((u32)(index), (u32)(count))
  #define Port_IndexOrFallback(index, count, fallback)          SafeIndex((u32)(index), (u32)(count), (u32)(fallback))
  #define Port_ReadU8(table, count, index, fallback) ReadU8((table), (u32)(count), (u32)(index), (u8)(fallback))
  #define Port_GridInBounds(x, y, width, height)     GridInBounds((s32)(x), (s32)(y), (s32)(width), (s32)(height))
  #define Port_GridReadU8(grid, x, y, width, height) GridReadU8((grid), (s32)(x), (s32)(y), (s32)(width), (s32)(height))
  #define Port_GridWriteU8(grid, x, y, width, height, value)                            \
      GridWriteU8((grid), (s32)(x), (s32)(y), (s32)(width), (s32)(height), (u8)(value))
  #define Port_ClampS16(value, min_value, max_value)  ClampS16((s32)(value), (s32)(min_value), (s32)(max_value))
  #define Port_SubSatU16(left, right)                 SubSatU16((u32)(left), (u32)(right))
  #define Port_SubSatU32(left, right)                 SubSatU32((u32)(left), (u32)(right))
  #define Port_MulSatU32(left, right)                 MulSatU32((u32)(left), (u32)(right))
  #define Port_AddSatU32(current, delta, limit)       AddSatU32((u32)(current), (s32)(delta), (u32)(limit))
  #define Port_LerpRatioU32(value, start, end, scale) LerpRatioU32((u32)(value), (u32)(start), (u32)(end), (u32)(scale))
  #define Port_PartyActorSlot(slot, count)            Port_ClampPartyActorSlot((slot), (count))
  #define Port_TurnRampSlot(slot, count)              Port_ClampTurnRampSlot((slot), (count))
  #define Port_TurnRampSlotU32(slot, count)           Port_ClampTurnRampSlotU32((slot), (count))
  #define Port_ActorSlotValid(slot, count)            InBounds((u32)(slot), (u32)(count))
  #define Port_WorldMapRegionIndex(idx, count)        SafeIndex((u32)(idx), (u32)(count), 0u)
  #define Port_MapGridCell(grid, x, y, width, height) Port_ReadMapGridCell((grid), (x), (y), (width), (height))

PORT_HELPER static inline int Port_ResetInvalidFadeStep(u32 step, u32 limit, u8 fade_slot, u32 fade_count,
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

PORT_HELPER static inline int Port_CancelMissingBattleTarget(u8 type_index, u8 none_val, u8 active_battler,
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

PORT_HELPER static inline s32 Port_TryFallbackFormationTarget(u8 party_count, u8 two_count, u8 three_count,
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

PORT_HELPER static inline int Port_IsPartyMemberMissing(s32 party_size, s32 slot_count, const u8* field_order,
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

PORT_HELPER static inline void Port_CopyCardDirEntry(char* dst, const char* src, u32 max_length) {
    u32 i;

    if (max_length == 0u) {
        return;
    }
    for (i = 0u; i + 1u < max_length && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
}

PORT_HELPER static inline int Port_CheckZeroProjectionDepth(s32 vz, s16* out_xy) {
    if (vz != 0) {
        return 0;
    }
    out_xy[0] = 0;
    out_xy[1] = 0;
    return 1;
}

PORT_HELPER static inline int Port_CheckZeroMoveTimer(u8 timer, s32* vel_z) {
    if (timer != 0) {
        return 0;
    }
    *vel_z = 0;
    return 1;
}

PORT_HELPER static inline int Port_CheckNullExamineRecord(const void* record, u8* direction, u8 saved_dir) {
    if (record != NULL) {
        return 0;
    }
    *direction = saved_dir;
    return 1;
}

PORT_HELPER static inline int Port_CheckNullExamineAction(const void* record, s32 msg_id, u8* request, u8 req_val,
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

PORT_HELPER static inline int Port_CheckInvalidIdentifyTarget(u8 selector, u8 party_count, u8 combatant_count,
                                                              u8* pick_vars) {
    if (selector >= party_count && selector < combatant_count) {
        return 0;
    }
    *pick_vars = 0;
    return 1;
}

PORT_HELPER static inline int Port_RunBattleEffectTarget(u8 type_index, u8 combatant_count, s32 action_id,
                                                         void (*load_effect)(s32), u8* ui_step) {
    if (type_index < combatant_count) {
        return 0;
    }
    load_effect(action_id);
    *ui_step += 1;
    return 1;
}

  #define Port_ReturnIfZeroDepth(vz, out_xy)                   \
      do {                                                     \
          if (Port_CheckZeroProjectionDepth((vz), (out_xy))) { \
              return;                                          \
          }                                                    \
      } while (0)

  #define Port_ReturnIfZeroMoveTimer(timer, vel_z)         \
      do {                                                 \
          if (Port_CheckZeroMoveTimer((timer), (vel_z))) { \
              return 0;                                    \
          }                                                \
      } while (0)

  #define Port_ReturnIfNullExamine(record, direction, saved_dir)                 \
      do {                                                                       \
          if (Port_CheckNullExamineRecord((record), (direction), (saved_dir))) { \
              return 0;                                                          \
          }                                                                      \
      } while (0)

  #define Port_GuardNullExamineAction(record, msg_id, request, req_val, step, set_step, request_message) \
      do {                                                                                               \
          if (Port_CheckNullExamineAction((record), (msg_id), (request), (req_val), (step), (set_step),  \
                                          (request_message))) {                                          \
              return;                                                                                    \
          }                                                                                              \
      } while (0)

  #define Port_GuardFadeStep(step, limit, fade_slot, fade_count, matches_owner, free_fade, flags, mask, mode,     \
                             saved_mode, step_out, reset_step)                                                    \
      do {                                                                                                        \
          if (Port_ResetInvalidFadeStep((step), (limit), (fade_slot), (fade_count), (matches_owner), (free_fade), \
                                        (flags), (mask), (mode), (saved_mode), (step_out), (reset_step))) {       \
              return;                                                                                             \
          }                                                                                                       \
      } while (0)

  #define Port_GuardIdentifyTarget(selector, party_count, combatant_count, pick_vars)                       \
      do {                                                                                                  \
          if (Port_CheckInvalidIdentifyTarget((selector), (party_count), (combatant_count), (pick_vars))) { \
              return;                                                                                       \
          }                                                                                                 \
      } while (0)

  #define Port_GuardMissingBattleTarget(type_index, none_val, active_battler, clear_pending, cancel_turn, actor_mode,  \
                                        is_player, actor_step, phase_mode, turns_mode, phase_step, phase_sub, ui_step) \
      do {                                                                                                             \
          if (Port_CancelMissingBattleTarget((type_index), (none_val), (active_battler), (clear_pending),              \
                                             (cancel_turn), (actor_mode), (is_player), (actor_step), (phase_mode),     \
                                             (turns_mode), (phase_step), (phase_sub), (ui_step))) {                    \
              return;                                                                                                  \
          }                                                                                                            \
      } while (0)

  #define Port_GuardBattleEffectTarget(type_index, combatant_count, action_id, load_effect, ui_step)                \
      do {                                                                                                          \
          if (Port_RunBattleEffectTarget((type_index), (combatant_count), (action_id), (load_effect), (ui_step))) { \
              return;                                                                                               \
          }                                                                                                         \
      } while (0)

  #define Port_GuardFormationTarget(party_count, two_count, three_count, formation, partial_limit, full_limit,         \
                                    is_blocked, next_random, none_val)                                                 \
      do {                                                                                                             \
          s32 port_fallback__ =                                                                                        \
              Port_TryFallbackFormationTarget((party_count), (two_count), (three_count), (formation), (partial_limit), \
                                              (full_limit), (is_blocked), (next_random), (none_val));                  \
          if (port_fallback__ >= 0) {                                                                                  \
              return (u8)port_fallback__;                                                                              \
          }                                                                                                            \
      } while (0)

  #define Port_GuardPartyRemove(party_size, slot_count, field_order, char_id)                    \
      do {                                                                                       \
          if (Port_IsPartyMemberMissing((party_size), (slot_count), (field_order), (char_id))) { \
              return;                                                                            \
          }                                                                                      \
      } while (0)

  #define Port_ReturnIfNull(ptr) ReturnIfNull(ptr)
  #define Port_OnNull(ptr, action) \
      do {                         \
          if ((ptr) == NULL) {     \
              action;              \
          }                        \
      } while (0)
  #define Port_ReturnIfOutOfBounds(idx, limit)           ReturnIfOob((u32)(idx), (u32)(limit))
  #define Port_ReturnValueIfOutOfBounds(idx, limit, ret) ReturnValueIfOob((u32)(idx), (u32)(limit), (ret))
  #define Port_OnOutOfBounds(idx, limit, action)     \
      do {                                           \
          if (!InBounds((u32)(idx), (u32)(limit))) { \
              action;                                \
          }                                          \
      } while (0)
  #define Port_BreakIfOutOfBounds(idx, limit) BreakIfOob((u32)(idx), (u32)(limit))

  #define Port_OnZeroSpeedScale(scales, idx, limit, on_invalid)                       \
      do {                                                                            \
          u32 port_index__ = (u32)(idx);                                              \
          if (!InBounds(port_index__, (u32)(limit)) || (scales)[port_index__] == 0) { \
              on_invalid;                                                             \
          }                                                                           \
      } while (0)

  #define Port_OnZeroScrollSpeed(entry, scales, limit, on_invalid)                                \
      do {                                                                                        \
          u8 port_scroll_mode__ = ((const u8*)(entry))[4];                                        \
          if (!InBounds(port_scroll_mode__, (u32)(limit)) || (scales)[port_scroll_mode__] == 0) { \
              on_invalid;                                                                         \
          }                                                                                       \
      } while (0)

  #define Port_OnZeroEntry(values, index, limit, on_invalid)                          \
      do {                                                                            \
          u32 port_index__ = (u32)(index);                                            \
          if (!InBounds(port_index__, (u32)(limit)) || (values)[port_index__] == 0) { \
              on_invalid;                                                             \
          }                                                                           \
      } while (0)

  #define Port_ReturnIfZeroDivisor(divisor) ReturnIfZero(divisor)
  #define Port_ReturnIfZero(value)          ReturnIfZero(value)
  #define Port_OnZeroDivisor(divisor, on_zero) \
      do {                                     \
          if ((divisor) == 0) {                \
              on_zero;                         \
          }                                    \
      } while (0)

  #define Port_SafeShiftCount(shift) ShiftMask((u32)(shift))

  #define Port_ZeroInit(array)                                                            \
      do {                                                                                \
          u32 port_zero_i__;                                                              \
          for (port_zero_i__ = 0u; port_zero_i__ < (u32)sizeof(array); port_zero_i__++) { \
              ((u8*)(array))[port_zero_i__] = 0u;                                         \
          }                                                                               \
      } while (0)

/* A saved PS1 record may be backed by an unaligned byte array. */
PORT_HELPER static inline void Port_CopyRecord(void* dst, const void* src, size_t bytes) {
    u8*       out = (u8*)dst;
    const u8* in  = (const u8*)src;
    size_t    i;
    for (i = 0; i < bytes; i++) {
        out[i] = in[i];
    }
}

  #define Port_LoadRecord(type, dst, src) Port_CopyRecord(&(dst), (src), sizeof(type))

PORT_HELPER static inline void Port_ZeroBytes(void* dst, uptr bytes) {
    uptr i;
    u8*  cursor = (u8*)dst;

    if (cursor == NULL) {
        return;
    }
    for (i = 0u; i < bytes; i++) {
        cursor[i] = 0u;
    }
}

PORT_HELPER static inline void Port_SetDefaultU16(u16* dst, u16 value) {
    if (dst != NULL) {
        *dst = value;
    }
}

PORT_HELPER static inline void Port_ClearMaskIf(u8* flags, u8 mask, int cond) {
    if (flags != NULL && cond) {
        *flags &= (u8)~mask;
    }
}

PORT_HELPER static inline void Port_SyncByteIfValid(u8* dst, u8 value, u8 invalid, u8 limit) {
    if (dst != NULL && value != invalid && value < limit) {
        *dst = value;
    }
}

PORT_HELPER static inline u16 Port_ClampPanelQuadCountValue(u16 count, const void* cursor, const void* base,
                                                            u32 elem_size, u32 cap) {
    uptr current_addr = (uptr)cursor;
    uptr base_addr    = (uptr)base;
    uptr end_addr     = base_addr + (uptr)cap * (uptr)elem_size;

    if (elem_size != 0u && current_addr >= base_addr && current_addr <= end_addr) {
        u32 used   = (u32)((current_addr - base_addr) / (uptr)elem_size);
        u32 remain = used < cap ? (cap - used) : 0u;
        return (u16)MinU32((u32)count, MinU32(remain, 255u));
    }
    return (u16)MinU32((u32)count, 255u);
}

  #define Port_ClampPanelQuadCount(count, cursor, base, cap)                                     \
      Port_ClampPanelQuadCountValue((count), (cursor), (base), (u32)sizeof(*(base)), (u32)(cap))

PORT_HELPER static inline s32 Port_ClampS32(s32 value, s32 min_value, s32 max_value) {
    return ClampS32(value, min_value, max_value);
}

PORT_HELPER static inline u8 Port_DecByteTimer(const u8* count) {
    if (count == NULL || *count == 0u) {
        return 0u;
    }
    return (u8)(*count - 1u);
}

  #define Port_CloseSelectionEffectVoice(entry_bank, retail_bank) SsSepClose(g_SelectionEffectVoices[(entry_bank)])

  #define Port_ReturnOverflowSlotIfOutOfBounds(index, limit, type) \
      do {                                                         \
          static type port_overflow_slot__;                        \
          if (!InBounds((u32)(index), (u32)(limit))) {             \
              return &port_overflow_slot__;                        \
          }                                                        \
      } while (0)

  #define Port_ReclaimBattleEffectSlot(effects, count, skip_mode, mode, effect_type) \
      do {                                                                           \
          u8 port_slot__;                                                            \
          for (port_slot__ = 0u; port_slot__ < (count); port_slot__++) {             \
              if ((effects)[port_slot__].slot_mode != (skip_mode)) {                 \
                  (effects)[port_slot__].header.flags = 1u;                          \
                  (effects)[port_slot__].slot_mode    = (mode);                      \
                  (effects)[port_slot__].effect_type  = (effect_type);               \
                  return port_slot__;                                                \
              }                                                                      \
          }                                                                          \
      } while (0)

  #define Port_GuardHeightSampleEdge(x, y, whole_x, whole_y, width, height)                  \
      do {                                                                                   \
          if (Port_IsHeightHalfCellOob((x), (y), (whole_x), (whole_y), (width), (height))) { \
              return 0;                                                                      \
          }                                                                                  \
      } while (0)

  #define Port_GuardHeightGetEdge(x, y, whole_x, whole_y, width, height, flags_bytes)        \
      do {                                                                                   \
          if (Port_IsHeightHalfCellOob((x), (y), (whole_x), (whole_y), (width), (height))) { \
              (flags_bytes)[0] = 0;                                                          \
              return 0;                                                                      \
          }                                                                                  \
      } while (0)

  #define Port_GuardDirCopyAndNext(dst, src, idx, limit, max_length, size_out, size_in) \
      do {                                                                              \
          if ((u32)(idx) < (u32)(limit)) {                                              \
              Port_CopyCardDirEntry((dst), (src), (u32)(max_length));                   \
              (size_out) = (size_in);                                                   \
              (idx)++;                                                                  \
          }                                                                             \
      } while (0)

  #define SYS_DISPATCH_CHECKED(table, count, idx)                                      \
      do {                                                                             \
          u32 port_index__ = (u32)(idx);                                               \
          if (InBounds(port_index__, (u32)(count)) && (table)[port_index__] != NULL) { \
              (table)[port_index__]();                                                 \
          }                                                                            \
      } while (0)

  #define SYS_DISPATCH_CHECKED_1(table, count, idx, record)                            \
      do {                                                                             \
          u32 port_index__ = (u32)(idx);                                               \
          if (InBounds(port_index__, (u32)(count)) && (table)[port_index__] != NULL) { \
              (table)[port_index__]((record));                                         \
          }                                                                            \
      } while (0)

  #define PORT_DEFINE_CALLBACK_ACCESSOR(ret_type, name, args, target) \
      PORT_HELPER ret_type(*name(void)) args {                        \
          return (ret_type(*) args)(void (*)(void))(target);          \
      }

#endif

#endif
