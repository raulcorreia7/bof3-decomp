/* plp349: plchar. */
#include "plp349_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateTeepoRouteMode(void) {
    CALL_GUEST(g_PlCharTeepoRouteStepHandlers[SELF(Actor)->header.step])();
}

/* func_801CE448 */
MATCH void PlChar_StartTurnTeepo(void) {
    CHAR_START_TURN(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}
