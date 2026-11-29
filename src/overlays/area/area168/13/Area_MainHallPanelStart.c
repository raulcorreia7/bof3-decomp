#include "area168_13.h"

/* func_801F3DB0 */
MATCH void Area_MainHallPanelStart(void) {
    Actor* scratch;
    Actor* work;

    scratch            = SELF(Actor);
    scratch->direction = FACING_UP;
    /* FAKE: retail splits the re-read across the copy so the row stays in
     * one register. */
    work               = SELF(Actor);
    scratch            = work;
    scratch->header.step++;
    COORD_INT(scratch->pos.z) = 0;
    scratch->gravity          = 0x28709126;
    scratch->screen_y         = 0;
    func_801F4158_area168(0, 1);
    func_801F4158_area168(1, 2);
}
