#include "area173_14.h"

/* func_801F3DC0 */
MATCH void Area_MyriaStationPanelOpen(void) {
    Actor* work;
    u16    screen_y;

    work           = SELF(Actor);
    screen_y       = work->screen_y + 0x10;
    work->screen_y = screen_y;
    if ((s16)screen_y >= 0xC0) {
        SELF(Actor)->header.step += 1;
    }
    Area_MyriaStationPanelDraw(0, SELF(Actor)->screen_y >= 0x80 ? -2 : -1);
    Area_MyriaStationPanelDraw(1, 1);
}
