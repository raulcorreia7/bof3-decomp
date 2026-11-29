#include "area168_13.h"

/* func_801F3F54 */
MATCH void Area_MainHallPanelOpen(void) {
    Actor* scratch;

    scratch = SELF(Actor);
    scratch->screen_y += 0x10;
    if (scratch->screen_y >= 0x80) {
        scratch->header.step++;
    }
    func_801F4158_area168(0, 0);
    func_801F4158_area168(1, 3);
}
