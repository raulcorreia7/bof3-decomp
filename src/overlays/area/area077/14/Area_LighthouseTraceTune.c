#include "area077_14.h"

/* Slides the HUD banner down while its scene flag is set and steps the task out
 * on a cancel press or when the banner reaches its stop line. */
/* func_801F2D0C */
MATCH void Area_LighthouseTraceTune(void) {
    u8  i;
    s16 count;

    /* FAKE: Area_LighthouseDrawPanel reads two arguments; the shared area prototype gives none. */
    ((void (*)(s32, s32))Area_LighthouseDrawPanel)(130, 10);
    i = 0;
    do {
        SELF(Actor)->screen_x++;
        if ((s16)SELF(Actor)->screen_x >= 72) {
            SELF(Actor)->screen_x = 0;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x25) != 0) {
            SELF(Actor)->screen_y -= 16;
            if (SELF(Actor)->screen_y < 512) {
                SELF(Actor)->screen_y = 512;
            }
            SELF(Actor)->unk_32 = SELF(Actor)->unk_32 + ((g_FrameCount & 3) == 0);
            if (SELF(Actor)->unk_32 >= 25) {
                SELF(Actor)->unk_32 = 24;
            }
            COORD_INT(SELF(Actor)->pos.x) = 0;
        }
        Area_LighthouseTraceShift(130, 10, SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->unk_32, COORD_INT(SELF(Actor)->pos.x));
        i++;
    } while (i < 2);

    Area_LighthouseDrawTrace(130, 10);
    if (LOW(SELF(Actor)->screen_y) == 0x180200) { /* screen_y 512 with the counter at 24 */
        SELF(Actor)->header.mode++;
    } else if (((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) != 0) || ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) != 0)) {
        SELF(Actor)->header.mode = 3;
    }
}
