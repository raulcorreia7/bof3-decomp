#include "area108_14.h"

/* func_801F2FC8 */
MATCH void Area_ZombieDragonInitShards(void) {
    u8 i;

    D_801F63EC = MEM_PTR(u8, AREA_WORK);
    i          = 0u;
    do {
        func_801F2F1C(D_801F63EC);
        D_801F63EC += 0x28;
        i += 1u;
    } while (i < 16u);
}
