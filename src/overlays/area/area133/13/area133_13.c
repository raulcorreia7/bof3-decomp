/* area133: one source file; the bytes show no boundary inside this image. */
#include "area133_13.h"

MATCH void func_801F2C1C(void) {
    Actor* work;

    work               = g_ScriptWorkRecord;
    g_UIMessageRequest = MESSAGE_NONE;
    work->args[0]      = D_801F3DF0[g_UIMessageChoice].unk_0;
    FAKE_BARRIER(); /* FAKE: re-reads the choice for the second byte. */
    work->args[1] = D_801F3DF0[g_UIMessageChoice].unk_1;
    FAKE_BARRIER(); /* FAKE: re-reads the choice for the dispatch. */
    switch (g_UIMessageChoice) {
        case 0:
        case 1:
            break;
        case 2:
            D_8014865F = 0;
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x1E;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.step     = 4;
            break;
        case 3:
        case 4:
        case 5:
            break;
    }
}

MATCH static void func_801F2CEC(void) {
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    SELF_SET((u8*)g_Game.members);
    index     = g_PartyFieldOrder[0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = D_801F2DD4[index];
    result    = Actor_ClaimSlot(3, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        SELF(Actor)->param.value = result;
    }
}

#include "overlays/area/shared/Area_SubCameraOffsetY4.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY4.inc.c"

/* func_801F2DBC */
#include "overlays/area/shared/Area_SaveLeaderFacing.inc.c"
