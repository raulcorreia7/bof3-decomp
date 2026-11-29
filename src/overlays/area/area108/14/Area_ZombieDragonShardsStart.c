#include "area108_14.h"

/* func_801F2C88 */
MATCH void Area_ZombieDragonShardsStart(void) {
    u8* work;

    Area_ZombieDragonInitShards();
    Area_ZombieDragonSplitModel();
    work = SELF(u8);
    work[1] += 1;
}
