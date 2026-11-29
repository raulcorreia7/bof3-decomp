/* scena18: one source file; the bytes show no boundary inside this image. */
#include "scena18_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801F6C0C(void) {
    /* Retail takes the handler index from the entry $v0; the uninitialised local reads it. */
    u32 index;

    SYS_DISPATCH_INDEX(D_801F6D6C, index);
}

MATCH void func_801F6C40(void) {
    D_80146872 = 1;
}

/* func_801F6C54 */
MATCH void Scene_ModeEnterArea(void) {
    D_80146872 = 2;
}

MATCH void func_801F6C68(void) {
    SYS_DISPATCH_BYTE(D_801F6D78, g_ScenarioState.state_04);
}

/* func_801F6CA4 */
MATCH void Scene_ModeIdle(void) {
}

#include "overlays/scenario/shared/Scene_DispatchActor.h"

MATCH void func_801F6CEC(void) {
}

MATCH s32 func_801F6CF4(void) {
    return 0;
}

MATCH s32 func_801F6CFC(void) {
    return 0;
}

#include "overlays/scenario/shared/Scene_SetPartyRyuYoungTeepoRei.h"

MATCH void func_801F6D50(void) {
}
