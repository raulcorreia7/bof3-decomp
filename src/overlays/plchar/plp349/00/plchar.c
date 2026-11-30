/* plp349: plchar. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801CE404 */
MATCH void PlChar_RunTeepoRouteMode(void) {
    g_PlCharTeepoRouteModeRoutines[SELF(Actor)->header.step]();
}

MATCH void PlChar_StartTurnTeepo(void) {
    CHAR_START_TURN(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}
