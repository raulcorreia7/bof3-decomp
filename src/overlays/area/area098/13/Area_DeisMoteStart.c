#include "area098_13.h"

/* func_801F3E64 */
MATCH void Area_DeisMoteStart(void) {
    Actor* work;

    Area_DeisClearMotes();
    work           = SELF(Actor);
    work->screen_x = 64;
    work->screen_y = 0;
    work->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
}
