/* area010: one source file; the bytes show no boundary inside this image. */
#include "area010_13.h"

/* func_801F2C04 */
#include "overlays/area/shared/Area_AnswerSelectValue.h"

/* func_801F2C44 */
#include "overlays/area/shared/Area_AnswerSelectValue_801F2C44.h"

/* func_801F2C84 */
#include "overlays/area/shared/Area_AnswerPickMessage.h"

/* func_801F2CB0 */
MATCH static void func_801F2CB0(void) {
    g_UIMessageRequest = D_801F3634[g_UIMessageChoice];
}

MATCH void func_801F2CDC(void) {
    SpawnedActor* slot;
    s32           index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x1C;
        slot->pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        slot->pos.y.fixed  = SELF(Actor)->pos.y.fixed;
    }
}
