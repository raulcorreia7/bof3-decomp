/* The scene lock toggle: step and start. */
#include "engine/game/00/game_00.h"
#include "menu/save_data.h"

/* func_8019AB5C */
MATCH void Scene_StepToggleLock(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer;
    if (timer == 0) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 28u);
        Actor_Clear();
        return;
    }
    work->timer = (timer - 1);
}

/* K&R call keeps a0 undisturbed; the callee ignores the argument. */

/* func_8019ABB0 */
/* Sets scene flag 28 and spawns the actor that clears it after the given frames. */
/* func_8019ABB0 */
MATCH void Scene_StartToggleLock(s32 frames) {
    u8 index;

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 4;
        g_SpawnedActors[index].layer        = frames;
        SYS_SetFlag(g_SaveData.scene_event_flags, 28);
    }
}
