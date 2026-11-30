#include "engine/slus/slus.h"

/* Copies count bytes from src to dest, front to back. */
/* func_80177CD4 */
MATCH void SYS_CopyBytes(u8* dest_base, u8* src_base, s32 count) {
    u8* dest;
    u8* src;
    s32 left;
    u8  value;

    dest  = dest_base;
    src  = src_base;
    left = count - 1;
    do {
        if (left == -1) {
            break;
        }
        value = *src;
        src += 1;
        left -= 1;
        *dest = value;
        dest += 1;
    } while (1);
}
