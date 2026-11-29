/* area035: one source file; the bytes show no boundary inside this image. */
#include "area035_13.h"

MATCH void func_801F2C04(void) {
    Area_BeginChoiceScript(1);
}

MATCH void func_801F2C74(void) {
    Area_BeginChoiceScript(2);
}

MATCH void func_801F2CE4(void) {
    Area_BeginChoiceScript(3);
}

MATCH void func_801F2D54(void) {
    FIELD(u8, g_CurrentActor, 0x74u) = (FIELD(u8, g_CurrentActor, 0x74u) & 0xFE);
    *SP_REF(s8*, 0x44)               = 0;
}
