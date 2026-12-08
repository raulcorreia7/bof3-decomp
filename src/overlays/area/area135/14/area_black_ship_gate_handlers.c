#include "area135_14.h"

/* D_801F6258 */
Callback g_AreaBlackShipGateStepHandlers[5] = {Area_BlackShipGateStart, Area_BlackShipGateWaitOpen,
                                               Area_BlackShipGateLower, Area_BlackShipGateWaitClose,
                                               Area_BlackShipGateRaise};
