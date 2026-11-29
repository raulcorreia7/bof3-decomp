#include "shop_00.h"

/* func_801D352C */
MATCH void Shop_Step8Step3(void) {
    volatile u8* timer;
    u8           temp;

    timer  = &D_80148654;
    temp   = *timer - 1;
    *timer = temp;
    if (temp == 0) {
        g_MenuStep.step = 1;
    }
}
