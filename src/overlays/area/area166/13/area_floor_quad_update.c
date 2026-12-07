/* area166: code that recurs in other area overlays. */
#include "area166_13.h"
#include "menu/save_data.h"

#include "overlays/area/shared/Area_FloorQuad.inc.c"

/* func_801F30D4 */
MATCH void Area_Update(void) {
    AREA_DRAW_FLOOR_QUAD((SELF(Actor)->direction << 21) | 0x151010F);
}

/* func_801F3418 */
MATCH static void Area_UpdateStep_801F3418(void) {
    SYS_DISPATCH_BYTE(D_801F3718 + 0x20, SELF(Actor)->header.step);
}

MATCH static void func_801F345C(void) {
    Actor* scratch;
    Actor* work;
    s32    index;
    s16    screen_y;

    scratch                = SELF(Actor);
    index                  = COORD_INT(scratch->pos.x);
    scratch->direction     = (COORD_INT(scratch->pos.y) == 0);
    work                   = SELF(Actor);
    COORD_INT(work->pos.x) = D_801F3748[index][0];
    COORD_INT(work->pos.y) = D_801F3748[index][1];
    COORD_INT(work->pos.z) = -128;

    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(work->pos.y) + 1) | COORD_HALF)) > COORD_HALF) {
        goto reset;
    }
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x))) > TO_COORD(1) && abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x) + 1)) > TO_COORD(1)) {
        goto reset;
    }
    screen_y       = -256;
    work->screen_y = screen_y;
    work->header.step++;
    return;

reset:
    SELF(Actor)->screen_y    = 0;
    SELF(Actor)->header.step = 3;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorAdvanceTimer.inc.c"

MATCH static void func_801F35B8(void) {
    u16 screen_y;

    screen_y              = SELF(Actor)->screen_y + 16;
    SELF(Actor)->screen_y = screen_y;
    if ((screen_y << 0x10) >= 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_Update();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

MATCH void func_801F3674(void) {
    Actor* record;

    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 3) {
        Scene_StartEvent(SCENE_EVENT_INN, 0x5);
        g_SaveData.scene_event.selection = 0xFF;
    }
    record          = (u8*)g_ScriptWorkRecord;
    record->args[0] = D_801F3940[g_UIMessageChoice * 2];
    /* FAKE: retail reloads the selection byte after the 0x18 store. */
    FAKE_BARRIER();
    record->args[1] = D_801F3941[g_UIMessageChoice * 2];
}
