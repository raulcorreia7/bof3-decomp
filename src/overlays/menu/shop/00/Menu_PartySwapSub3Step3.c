#include "shop_00.h"

/* func_801DEE20 */
MATCH void Menu_PartySwapSub3Step3(void) {
    if (WINDOW_EFFECT_IDLE()) {
        D_80148654          = 0;
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
        D_8014865F          = 1;
    }
}
