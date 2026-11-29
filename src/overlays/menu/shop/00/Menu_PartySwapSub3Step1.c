#include "shop_00.h"

/* func_801DE8E8 */
MATCH void Menu_PartySwapSub3Step1(void) {
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    volatile u8* timer = &D_80148654;
    u8           count;

    func_801DF90C();
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        D_80148652 += 1;
    }
}
