#include "area135_14.h"

/* D_801F6258 */
GuestCallback g_AreaBlackShipGateStepHandlers[5] = {
    GUEST_CELL(Area_BlackShipGateStart), GUEST_CELL(Area_BlackShipGateWaitOpen), GUEST_CELL(Area_BlackShipGateLower),
    GUEST_CELL(Area_BlackShipGateWaitClose), GUEST_CELL(Area_BlackShipGateRaise)};
