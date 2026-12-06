/* area034: one source file; the bytes show no boundary inside this image. */
#include "area034_13.h"

MATCH void func_801F2C04(void) {
    u8* step;

    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_SceneEventState.selection = 5;
            break;
        case 1:
            g_SceneEventState.selection = 4;
            break;
        default:
            goto resume;
    }
    step  = &g_SceneEventState.mode;
    *step = 5;
    SYS_SetFlag(step + 0x63D, 30);
resume:
    if (g_UIMessageChoice != 2 && g_ScenarioState.scenario_id == 8 && SYS_TestFlag(g_SceneFlags, 3) == 0) {
        g_SceneEventState.mode = 0;
        Game_SetScriptActive();
        Scene_SetupParty(2);
        g_ScenarioState.step     = 2;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801F2CDC */
MATCH static void Area_SkipScriptUnlessRyu(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_RYU_ADULT) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 0x15);
    }
}

MATCH static void func_801F2D1C(void) {
    SpawnedActor* slot;
    u8            index;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    index                         = SELF(Actor)->param.actor_slot;
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x51;
        slot->header.mode  = 6;
        slot->pos.x.fixed  = TO_COORD(54);
        slot->pos.y.fixed  = TO_COORD(66);
        slot->pos.z.fixed  = Area_HeightSample(slot->pos.x.fixed, TO_COORD(66)) << 0x10;
    }
}

/* func_801F2DC4 */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SceneEventFlags, 109);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SceneEventFlags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SceneEventFlags, 113);
    return 0;
}
