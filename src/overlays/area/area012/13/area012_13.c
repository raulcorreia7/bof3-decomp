/* area012: one source file; the bytes show no boundary inside this image. */
#include "area012_13.h"

MATCH static s32 Area_WaitForSceneFlag(void) {
    if (!SYS_TestFlag(g_SceneFlags, 14)) {
        g_ScriptState->cursor -= 2;
    }
}
