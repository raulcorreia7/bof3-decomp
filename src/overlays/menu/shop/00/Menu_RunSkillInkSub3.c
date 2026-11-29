#include "shop_00.h"

/* func_801E092C */
MATCH void Menu_RunSkillInkSub3(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub3StepRoutines, g_MenuStep.state);
}
