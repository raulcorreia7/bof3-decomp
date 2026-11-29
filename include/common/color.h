#ifndef COMMON_COLOR_H
#define COMMON_COLOR_H

#include "types.h"

/* One red, green and blue level a byte wide, without the SDK's fourth byte; CVECTOR is the padded form.
 * Enemy colour tables use it as a row. */
typedef struct ColorRGB8 {
    u8 r;
    u8 g;
    u8 b;
} ColorRGB8;

/* Signed per-channel colour shift of a palette fade; each channel is added to the colours it fades. */
typedef struct ColorDelta8 {
    s8 r;
    s8 g;
    s8 b;
} ColorDelta8;

/* One red, green and blue level a halfword wide. */
typedef struct ColorRGB16 {
    u16 r;
    u16 g;
    u16 b;
} ColorRGB16;

ASSERT_SIZE(ColorRGB8, 0x03);
ASSERT_OFFSET(ColorRGB8, b, 0x02);
ASSERT_SIZE(ColorDelta8, 0x03);
ASSERT_OFFSET(ColorDelta8, b, 0x02);
ASSERT_SIZE(ColorRGB16, 0x06);
ASSERT_OFFSET(ColorRGB16, b, 0x04);

#endif
