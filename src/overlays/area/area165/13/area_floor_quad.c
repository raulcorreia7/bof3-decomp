/* area165: code that recurs in other area overlays. */
#include "area165_13.h"

/* func_801F30D4 */
#include "overlays/area/shared/Area_UpdateFloorQuad.inc.c"

/* func_801F3418 */
MATCH static void Area_UpdateStep_801F3418(void) {
    SYS_DISPATCH_BYTE(D_801F3594 + 0x1C, SELF(Actor)->header.step);
}

MATCH static void func_801F345C(void) {
    Actor* work;
    Actor* check;
    s32    index;
    s32    next_x;
    s32    next_y;
    u8     state;

    work                    = SELF(Actor);
    work->direction         = COORD_INT(work->pos.y) == 0;
    index                   = COORD_INT(work->pos.x) * 2;
    check                   = SELF(Actor);
    next_x                  = D_801F35C0[index];
    COORD_INT(check->pos.x) = next_x;
    next_y                  = D_801F35C1[index];
    state                   = check->header.step;
    COORD_INT(check->pos.z) = -128;
    check->screen_y         = 256;
    COORD_INT(check->pos.y) = next_y;
    check->header.step      = state + 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorAdvanceTimer.inc.c"

MATCH static void func_801F3518(void) {
    u16 screen_y;

    screen_y              = SELF(Actor)->screen_y - 0x10;
    SELF(Actor)->screen_y = screen_y;
    if ((screen_y << 0x10) <= 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_Update();
}
