/* Starts the turn to the nearer of facings 3 and 5: stores that facing and its Actor_GetTurnStep sign, sets the timer byte to 2 and advances the task state; on scenario 15 it only clears the panel mode byte. */
#include "overlays/plchar/shared/PlChar_StartFacingTurnBody.inc.c"

/* func_801CE664 (plp478), func_801CEA44 (plp578), func_801CEC40 (plp278, plp27a), func_801CEE5C (plp247), func_801CF4F0 (plp678), func_801CF70C (plp467) */
MATCH void PlChar_StartFacingTurn(void) {
    PLCHAR_START_FACING_TURN_BODY();
}
