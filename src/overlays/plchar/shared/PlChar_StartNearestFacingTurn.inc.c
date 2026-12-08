/* Starts the turn to the nearer of directions 3 and 5; during scenario 15 it only clears the panel mode byte. */
#include "overlays/plchar/shared/PlChar_StartFacingTurnBody.inc.c"

/* func_801CFCE8 (plp267), func_801CF23C (plp257), func_801CEC60 (plp457), func_801CFAEC (plp567) */
MATCH void PlChar_StartNearestFacingTurn(void) {
    PLCHAR_START_FACING_TURN_BODY();
}
