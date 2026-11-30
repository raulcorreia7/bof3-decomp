/* The stat adds of a character: capped stat, willpower, stat, points, resistance and percent. */
#include "engine/slus/slus.h"

/* Adds delta to *value unless already 999, clamps at 999. */
MATCH s32 Char_AddCappedStat(u16* value, s32 delta) {
    u16 cur;
    u16 next;

    cur = *value;
    if ((cur & HALF_MASK) == 0x3E7) {
        return 0;
    }
    next   = (cur + delta);
    *value = next;
    if ((next & HALF_MASK) >= 0x3E8U) {
        *value = 0x3E7;
    }
    return 1;
}

/* Adds delta to *value unless already 99, clamps at 99. delta is unsigned: a decrement is not representable in this path, so a negative delta would wrap to a large byte and clamp to 99. */
MATCH s32 Char_AddWillpower(u8* value, u16 delta) {
    u8 cur;
    u8 next;

    cur = *value;
    if ((cur & BYTE_MASK) == 0x63) {
        return 0;
    }
    next   = (cur + delta);
    *value = next;
    if ((next & BYTE_MASK) >= 0x64U) {
        *value = 0x63;
    }
    return 1;
}

/* Moves the 16-bit record value toward its 999/0 bounds by delta, clamping at the crossed bound and returning the remaining distance. */
MATCH s16 Char_AddStat(u16* value, s16 delta) {
    u16 cur;
    u16 next;
    s16 result;

    cur = *value;
    if (delta > 0) {
        if (cur != 0x3E7) {
            next   = (cur + delta);
            *value = next;
            if (next >= 0x3E8U) {
                *value = 0x3E7;
                result = 0x3E7 - cur;
                return result;
            }
        }
        return 0;
    }
    if (delta < 0) {
        if (cur != 0) {
            next   = (cur + delta);
            *value = next;
            if ((s16)next >= 0) {
                return 0;
            }
            *value = 0;
            result = -cur;
            return result;
        }
    }
    return 0;
}

/* Steps *value toward limit by delta, clamping upward at limit and downward at zero. */
MATCH s16 Char_AddPoints(u16* value, u16 limit, s16 delta) {
    u16 cur;
    u16 next;

    cur = *value;
    if (delta > 0) {
        if (cur == limit)
            return 0;
        next   = (cur + delta);
        *value = next;
        if (limit < next) {
            *value = limit;
            return (limit - cur);
        }
        return delta;
    }
    if (delta < 0) {
        if (cur == 0)
            return 0;
        next   = (cur + delta);
        *value = next;
        if ((s16)next < 0) {
            *value = 0;
            return (0 - cur);
        }
        return delta;
    }
    return 0;
}

/* Modifies a bounded byte counter by a signed delta: positive delta: increment counter, cap at 6 negative delta: decrement counter, floor at 0 zero delta:     set counter to 7 (special max) Returns 1 if the counter value changed, 0 otherwise. */
MATCH s32 Char_AddResistance(u8* counter, s32 delta) {
    s32 signed_delta;

    signed_delta = (s8)delta;

    if (signed_delta > 0) {
        if (*counter >= 6) {
            return 0;
        }
        *counter = (*counter + delta);
        if (*counter >= 7) {
            *counter = 6;
        }
        return 1;
    }

    if (signed_delta < 0) {
        if (*counter >= 6) {
            return 0;
        }
        *counter = (*counter + delta);
        if ((s8)*counter < 0) {
            *counter = 0;
        }
        return 1;
    }

    if (*counter >= 7) {
        return 0;
    }
    *counter = 7;
    return 1;
}

/* Moves the 8-bit record value toward its 100/0 bounds by delta, clamping at the crossed bound; a value already at 100 stays put. */
MATCH u32 Char_AddPercent(u8* value, u8 delta) {
    u8 cur;

    cur = *value;
    if ((cur & BYTE_MASK) == 0x64) {
        return 0;
    }
    cur    = (cur + delta);
    *value = cur;
    if ((s8)cur < 0) {
        *value = 0;
    }
    if (*value < 0x65U) {
        return 1;
    }
    *value = 0x64;
    return 1;
}
