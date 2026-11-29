#include "area172_13.h"

/* func_801F49DC */
MATCH void Area_TeepoFightSpawnEffect92(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x92;
        g_SpawnedActors[actor_index].unk_29       = 4;
        g_SpawnedActors[actor_index].screen_x     = 0;
        g_SpawnedActors[actor_index].screen_y     = 0;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}
