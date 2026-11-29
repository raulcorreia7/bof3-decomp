#include "area173_14.h"

/* func_801F3C9C */
MATCH void Area_MyriaStationPanelWaitNear(void) {
    s32 trigger;

    trigger = 0;
    if (g_AreaSceneMode == 1) {
        trigger         = 1;
        g_AreaSceneMode = 0;
    }
    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1) | COORD_HALF)) <= COORD_HALF &&
        abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(2)) {
        trigger = 1;
    }
    if (trigger == 0) {
        return;
    }
    SYS_ClearFlag(g_SceneEventFlags, SELF(Actor)->direction);
    if (g_GameStateIndex == GAME_REQUEST_IDLE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    }
    SELF(Actor)->header.step++;
    Area_MyriaStationPanelDraw(0, 1);
    Area_MyriaStationPanelDraw(1, 1);
}
