#include "shop_00.h"

/* func_801E254C */
MATCH void Shop_Step9Sub1Step2(void) {
    volatile u8* timer;
    u8           temp;

    timer  = &D_80148654;
    temp   = *timer - 1;
    *timer = temp;
    if (temp == 0) {
        D_80148652 -= 2;
    }
}
