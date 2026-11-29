#include "area082_13.h"

/* func_801F3470 */
MATCH void Area_AngelTowerSparkSettle(void) {
    if (Area_StepSparks() == 0) {
        SELF(Actor)->unk_32 = 0x10;
        SELF(Actor)->header.mode++;
    }
}
