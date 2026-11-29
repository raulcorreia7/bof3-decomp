#include "engine/game/00/game_00.h"

/* func_80198C38 */
MATCH void UI_WindowWaitEffect(u8 wait_steps) {
    do {
        SYS_ThreadWait(1);
        if (WINDOW_EFFECT_IDLE() && wait_steps == 0) {
            SYS_ThreadWait(1);
            break;
        }
        Game_MenuUpdateFrame();
    } while (WINDOW_EFFECT_BUSY());
}
