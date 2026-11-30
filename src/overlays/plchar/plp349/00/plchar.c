/* plp349: plchar. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

/* func_801CE404 */
MATCH static void PlChar_RunTeepoRouteMode(void) {
    g_PlCharTeepoRouteModeHandlers[SELF(Actor)->header.step]();
}

MATCH static void PlChar_StartTurnTeepo(void) {
    CHAR_START_TURN(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}
