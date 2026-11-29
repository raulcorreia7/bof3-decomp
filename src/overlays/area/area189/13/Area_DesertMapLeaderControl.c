#include "area189_13.h"

/* Runs one step of the talk-and-turn phase: the pad's turn step decides whether the
 * camera angle advances, the actor walks into the exit cells, or the area message
 * starts. Message path 2 writes the state byte through its pointer, path 3 by name. */
/* func_801F518C */
MATCH void Area_DesertMapLeaderControl(void) {
    u8*  state;
    u16* angle;
    s32  x;
    s32  y;

    if (GAME_SCRIPT_ACTIVE()) {
        return;
    }
    if (g_Game.walk_flags & AREA_WALK_ENTRY_PENDING) {
        return;
    }
    state = &g_GameStateIndex;
    if (*state != GAME_REQUEST_IDLE) {
        return;
    }
    if (Area_DesertMapExitButton() & BYTE_MASK) {
        return;
    }
    if (Area_DesertMapMenuButton() & BYTE_MASK) {
        return;
    }
    switch (Area_DesertMapReadDirection() & BYTE_MASK) {
        case 0:
            SELF(Actor)->timer = 0;
            Area_DesertMapLeaderHalt();
            break;
        case 1:
            g_Game.current->u.field.mode.unsigned_value = 1;
            angle                                       = &D_801492DC;
            *angle                                      = (*angle + (s8)SELF(Actor)->param.unk_0B) & 0xFFF;
            SELF(Actor)->header.step                    = 4;
            break;
        case 2:
            Area_DesertMapStartMove();
            x = SELF(Actor)->pos.x.fixed + SELF(Actor)->vel.x * SELF(Actor)->timer;
            y = SELF(Actor)->pos.y.fixed + SELF(Actor)->vel.y * SELF(Actor)->timer;
            if ((u32)((x >> 24) - 0x10) < 5 && (y >> 24) >= 0x18) {
                UI_MessageStartArea(MSG_AREA189_ASK_RETURN_BASE_CAMP);
                *state = GAME_REQUEST_MESSAGE;
                Area_DesertMapLeaderHalt();
                return;
            } else if (SYS_TestFlag(g_SceneFlagRows[SCENARIO_DESERT_OF_DEATH], 4) && (u32)((x >> 24) - 0x15) < 5 && (y >> 24) < 0xF) {
                MESSAGE_START_WAIT(MSG_AREA189_ASK_RETURN_OASIS);
                Area_DesertMapLeaderHalt();
                return;
            }
            SELF(Actor)->timer--;
            Area_DesertMapStepMove();
            g_Game.current->u.field.mode.unsigned_value = 1;
            SELF(Actor)->header.step                    = 3;
            break;
    }
}
