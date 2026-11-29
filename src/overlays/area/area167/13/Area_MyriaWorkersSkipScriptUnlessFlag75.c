#include "area167_13.h"

/* func_801F40F4 */
MATCH void Area_MyriaWorkersSkipScriptUnlessFlag75(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 75) == 0) {
        g_ScriptState->cursor += 3;
    }
}
