#include "start_08.h"

/* func_801D2E48 */
MATCH void Menu_StartStep2Step1(void) {
    u8* timer;
    u8  count;

    Menu_DrawClutStrip(g_WindowClut);
    timer = &D_80148654;
    if (TIMER_EXPIRED(*timer)) {
        count      = D_80148651;
        *timer     = 0;
        D_80148651 = count + 1;
    }
}
