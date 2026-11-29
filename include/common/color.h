#ifndef COMMON_COLOR_H
#define COMMON_COLOR_H

#include "types.h"

/* The SDK's CVECTOR where the layout is the SDK's four bytes (r, g, b, code); otherwise RGB<U|S><bits>: three channels r, g, b of that sign and width.
 * What a value is used for (a tint, a fade step, a palette row) belongs in the member's name, not the type. */

typedef struct RGBU8 {
    u8 r;
    u8 g;
    u8 b;
} RGBU8;

typedef struct RGBS8 {
    s8 r;
    s8 g;
    s8 b;
} RGBS8;

typedef struct RGBU16 {
    u16 r;
    u16 g;
    u16 b;
} RGBU16;

ASSERT_SIZE(RGBU8, 0x03);
ASSERT_OFFSET(RGBU8, b, 0x02);
ASSERT_SIZE(RGBS8, 0x03);
ASSERT_OFFSET(RGBS8, b, 0x02);
ASSERT_SIZE(RGBU16, 0x06);
ASSERT_OFFSET(RGBU16, b, 0x04);

#endif
