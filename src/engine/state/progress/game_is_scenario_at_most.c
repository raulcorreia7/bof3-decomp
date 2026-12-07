#include "engine/slus/slus.h"

/* Returns 1 when g_SceneRecord.ubyte is at most the first byte of the record at cursor. */
/* func_8015B7C4 */
MATCH u8 Game_IsScenarioAtMost(u8** cursor) {
    u32 result;

    result = **cursor;
    if (g_SceneRecord.ubyte > result) {
        /* the global is at or below the record byte */
        return 0;
    }
    result = 1;
    return result;
}
