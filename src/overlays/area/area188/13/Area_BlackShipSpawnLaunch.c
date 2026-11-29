#include "area188_13.h"

/* func_801F4B24 */
MATCH void Area_BlackShipSpawnLaunch(void) {
    s32           slot;
    SpawnedActor* spawned_actor;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        spawned_actor               = &g_SpawnedActors[slot];
        spawned_actor->header.flags = 1;
        spawned_actor->type         = 0xB9;
    }
}
