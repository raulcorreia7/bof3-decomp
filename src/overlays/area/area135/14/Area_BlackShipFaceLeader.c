#include "area135_14.h"

/* func_801F44E0 */
MATCH void Area_BlackShipFaceLeader(void) {
    u8 slot = g_GameState - g_Game.members;

    if (slot != 0) {
        SELF(Actor)->direction = g_Game.members[0].facing;
        Script_Select(SELF(Actor)->direction);
    }
}
