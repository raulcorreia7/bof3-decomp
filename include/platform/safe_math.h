#ifndef PLATFORM_SAFE_MATH_H
#define PLATFORM_SAFE_MATH_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

#ifndef S16_MAX
  #define S16_MAX 32767
#endif
#ifndef S16_MIN
  #define S16_MIN (-32768)
#endif
#ifndef U16_MAX
  #define U16_MAX 65535u
#endif
#ifndef S32_MIN
  #define S32_MIN (-2147483647 - 1)
#endif
#ifndef U32_MAX
  #define U32_MAX 0xFFFFFFFFu
#endif
#ifndef SHIFT_MASK_32
  #define SHIFT_MASK_32 31u
#endif

/*
 * Organic checked arithmetic helpers.
 *
 * Under MATCHING=1 every helper expands to the exact retail C expression so
 * GCC 2.7.2 emits byte-identical PS1 machine code. Under !MATCHING each helper
 * is a typed static inline function with single-evaluation semantics and
 * defined behavior on division by zero, INT32_MIN/-1, shift overflow, and
 * integer wraparound.
 */
#if MATCHING

  #define DivSafe(num, den)                      ((num) / (den))
  #define DivSafeU32(num, den)                   ((num) / (den))
  #define RemSafe(val, den)                      ((val) % (den))
  #define ModSafe(val, den)                      ((val) % (den))
  #define ModSafeU32(val, den)                   ((val) % (den))
  #define SubWrap32(a, b)                        ((a) - (b))
  #define MulWrap32(a, b)                        ((a) * (b))
  #define Shl32(value, shift)                    ((value) << (shift))
  #define ShiftMask(shift)                       (shift)
  #define MinS32(a, b)                           ((a) < (b) ? (a) : (b))
  #define MaxS32(a, b)                           ((a) > (b) ? (a) : (b))
  #define ClampS32(value, min_value, max_value)  (value)
  #define MinU32(a, b)                           ((a) < (b) ? (a) : (b))
  #define MaxU32(a, b)                           ((a) > (b) ? (a) : (b))
  #define ClampU32(value, min_value, max_value)  (value)
  #define ClampS16(value, min_value, max_value)  (value)
  #define ClampU16(value, min_value, max_value)  (value)
  #define ClampU8(value, min_value, max_value)   (value)
  #define SubSatU16(left, right)                 ((left) - (right))
  #define SubSatU32(left, right)                 ((left) - (right))
  #define MulSatU32(left, right)                 ((left) * (right))
  #define AddSatU32(current, delta, limit)       ((current) + (delta))
  #define LerpRatioU32(value, start, end, scale) (((value) - (start)) * (scale) / ((end) - (start)))

#else

PORT_HELPER static inline s32 MinS32(s32 a, s32 b) {
    return a < b ? a : b;
}

PORT_HELPER static inline s32 MaxS32(s32 a, s32 b) {
    return a > b ? a : b;
}

PORT_HELPER static inline s32 ClampS32(s32 value, s32 min_value, s32 max_value) {
    return MinS32(MaxS32(value, min_value), max_value);
}

PORT_HELPER static inline u32 MinU32(u32 a, u32 b) {
    return a < b ? a : b;
}

PORT_HELPER static inline u32 MaxU32(u32 a, u32 b) {
    return a > b ? a : b;
}

PORT_HELPER static inline u32 ClampU32(u32 value, u32 min_value, u32 max_value) {
    return MinU32(MaxU32(value, min_value), max_value);
}

PORT_HELPER static inline s32 DivSafe(s32 num, s32 den) {
    if (den == 0) {
        return 0;
    }
    if (num == S32_MIN && den == -1) {
        return S32_MIN;
    }
    return num / den;
}

PORT_HELPER static inline u32 DivSafeU32(u32 num, u32 den) {
    return den != 0u ? num / den : 0u;
}

PORT_HELPER static inline s32 RemSafe(s32 val, s32 den) {
    if (den == 0 || (val == S32_MIN && den == -1)) {
        return 0;
    }
    return val % den;
}

PORT_HELPER static inline s32 ModSafe(s32 val, s32 den) {
    if (den <= 0) {
        return 0;
    }
    return val % den;
}

PORT_HELPER static inline u32 ModSafeU32(u32 val, u32 den) {
    return den != 0u ? val % den : 0u;
}

PORT_HELPER static inline s32 SubWrap32(s32 a, s32 b) {
    return (s32)((u32)a - (u32)b);
}

/* The R3000 stores the low product word before fixed-point rescaling. */
PORT_HELPER static inline s32 MulWrap32(s32 a, s32 b) {
    return (s32)((u32)a * (u32)b);
}

PORT_HELPER static inline s32 Shl32(s32 value, u32 shift) {
    return (s32)((u32)value << (shift & SHIFT_MASK_32));
}

PORT_HELPER static inline u32 ShiftMask(u32 shift) {
    return shift & SHIFT_MASK_32;
}

PORT_HELPER static inline s16 ClampS16(s32 value, s32 min_value, s32 max_value) {
    return (s16)ClampS32(value, min_value, max_value);
}

PORT_HELPER static inline u16 ClampU16(s32 value, u16 min_value, u16 max_value) {
    return (u16)ClampS32(value, (s32)min_value, (s32)max_value);
}

PORT_HELPER static inline u8 ClampU8(s32 value, u8 min_value, u8 max_value) {
    return (u8)ClampS32(value, (s32)min_value, (s32)max_value);
}

PORT_HELPER static inline u16 SubSatU16(u32 left, u32 right) {
    return right >= left ? 0u : (u16)(left - right);
}

PORT_HELPER static inline u32 SubSatU32(u32 left, u32 right) {
    return right >= left ? 0u : (left - right);
}

PORT_HELPER static inline u32 MulSatU32(u32 left, u32 right) {
    if (left != 0u && right > U32_MAX / left) {
        return U32_MAX;
    }
    return left * right;
}

PORT_HELPER static inline u32 AddSatU32(u32 current, s32 delta, u32 limit) {
    u32 magnitude;

    if (delta < 0) {
        magnitude = (u32)(-(delta + 1)) + 1u;
        if (magnitude >= current) {
            return 0u;
        }
        return MinU32(current - magnitude, limit);
    }
    magnitude = (u32)delta;
    if (magnitude > limit || current >= limit - magnitude) {
        return limit;
    }
    return current + magnitude;
}

PORT_HELPER static inline u32 LerpRatioU32(u32 value, u32 start, u32 end, u32 scale) {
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
    if (progress <= U32_MAX / scale) {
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

#endif

#endif /* PLATFORM_SAFE_MATH_H */
