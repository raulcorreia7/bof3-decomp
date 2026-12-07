#include "engine/slus/slus.h"

/* Copies at most (limit & 0xFF) bytes from src to dest, stopping at a NUL byte, and NUL-terminates the destination. */
/* func_801501E4 */
MATCH void SYS_CopyString(u8* dest, u8* src, s32 limit) {
    u32 count;
    u32 index;
    u8  byte;

    count = limit & BYTE_MASK;
    index = 0;
    if (count != 0) {
        do {
            byte = *src;
            if (byte == 0) {
                break;
            }
            *dest = byte;
            src += 1;
            index += 1;
            dest += 1;
        } while ((index & BYTE_MASK) < count);
    }
    *dest = 0;
}
