#include "area172_13.h"

/* func_801F4DE0 */
MATCH void Area_TeepoPanelGrow(void) {
    Actor* work;
    u16    screen_x;
    u8*    counter;

    work           = SELF(Actor);
    screen_x       = work->screen_x + 0xA;
    work->screen_x = screen_x;
    if ((s16)screen_x >= 0x191) {
        counter = &g_ScenarioState.step;
        *counter += 1;
        work->header.mode = 2;
    }
    Area_TeepoFightDrawPanel(220, 200);
    Area_TeepoDrawShade((s16)SELF(Actor)->screen_x, 0xC8);
}
