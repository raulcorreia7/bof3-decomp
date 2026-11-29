#include "shop_00.h"

/* func_801DFDB8 */
MATCH void Menu_RunSkillInkSub2(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub2StepRoutines, g_MenuStep.state);
}
