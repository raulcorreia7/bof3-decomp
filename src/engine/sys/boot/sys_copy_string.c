#include "engine/slus/slus.h"

/* Copies at most (limit & 0xFF) bytes from src to dest, stopping at a NUL byte, and NUL-terminates the destination. */
MATCH void SYS_CopyString(u8* dest, u8* src, s32 limit) {
    u32 count;
    u32 index;
    u8  value;

    count = limit & BYTE_MASK;
    index = 0;
    if (count != 0) {
        do {
            value = *src;
            if (value == 0) {
                break;
            }
            *dest = value;
            src += 1;
            index += 1;
            dest += 1;
        } while ((index & BYTE_MASK) < count);
    }
    *dest = 0;
}
