/* area071: one source file; the bytes show no boundary inside this image. */
#include "area071_13.h"

/* func_801F2C04 */
MATCH static void Area_SpawnLinkedEffect(void) {
    u8 actor_slot;

    actor_slot                  = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = actor_slot;
    if (actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[actor_slot].header.flags          = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x3C;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].link = g_CurrentActor - g_Actors;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
}

#include "game/spawn.h"

MATCH static void func_801F2CF4(void) {
    u8 index;

    index                       = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = index;
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags               = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x25;
    }
}
