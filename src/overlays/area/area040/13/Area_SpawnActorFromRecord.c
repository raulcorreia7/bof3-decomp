#include "area040_13.h"

/* func_801F2C04 */
MATCH s32 Area_SpawnActorFromRecord(void) {
    s16 slot;

    slot = SP_REF(s16, 0x0u) = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        Actor_SpawnFromRecord(D_801F4970);
    } else {
        g_ScriptState->cursor -= 2;
    }
}
