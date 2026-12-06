/* area001: one source file; the bytes show no boundary inside this image. */
#include "area001_13.h"

#include "overlays/area/shared/UI_MessageClear.inc.c"

#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F2C88 */
MATCH static void Area_SetScriptActorSlot(void) {
    g_ScriptVars[3] = g_CurrentActor - g_Actors;
}

MATCH static void func_801F2CD4(void) {
    u8 actor_slot;

    if (g_ScriptVars[2] < 7) {
        return;
    }
    if (g_FrameCount & 0x7) {
        return;
    }
    actor_slot                  = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = actor_slot;
    if (actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[actor_slot].header.flags                = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type       = 0xB;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_1C = 5;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].unk_07     = 3;
}
