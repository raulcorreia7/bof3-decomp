#include "area012_13.h"

/* func_801F2C04 */
MATCH s32 Area_WaitForSceneFlag(void) {
    if (!SYS_TestFlag(g_SceneFlags, 14)) {
        g_ScriptState->cursor -= 2;
    }
}
