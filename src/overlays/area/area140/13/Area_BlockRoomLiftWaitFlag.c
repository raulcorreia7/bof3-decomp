#include "area140_13.h"

/* func_801F33FC */
MATCH void Area_BlockRoomLiftWaitFlag(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (direction != SYS_TestFlag(g_SceneEventFlags, (s32)SELF(Actor)->param.scene_event_flag) &&
        (s8)Area_BlockRoomMemberNear(SELF(Actor)->pos.x.fixed | 0x8000, SELF(Actor)->pos.y.fixed | 0x8000) < 0) {
        Area_CellSetPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        }
        Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
    }
}
