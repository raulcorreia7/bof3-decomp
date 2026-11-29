#include "area173_14.h"

/* func_801F3BD8 */
MATCH void Area_MyriaStationPanelPlace(void) {
    s32 index;

    index                         = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->param.unk_0B     = index;
    COORD_INT(SELF(Actor)->pos.x) = D_801F5304[index].x;
    COORD_INT(SELF(Actor)->pos.y) = D_801F5304[index].y;
    SELF(Actor)->direction        = D_801F5308[index];
    SYS_SetFlag(g_SceneEventFlags, SELF(Actor)->direction);
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.step++;
    Area_MyriaStationPanelDraw(0, 1);
    Area_MyriaStationPanelDraw(1, 1);
}
