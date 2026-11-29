#include "area108_14.h"

/* func_801F3034 */
MATCH s32 Area_ZombieDragonDrawShards(void) {
    u8  scratch[32];
    u8  i;
    s32 result;

    Camera_SetMatrix(scratch);

    result     = 0;
    D_801F63EC = MEM_PTR(u8, AREA_WORK);
    i          = 0u;

    do {
        if (D_801F63EC[0] != 0u) {
            D_801F56F4[D_801F63EC[1]]();
            Area_ZombieDragonDrawShard(D_801F63EC);
            result = 1;
        }

        D_801F63EC += 0x28;
        i += 1u;
    } while (i < 16u);

    return result;
}
