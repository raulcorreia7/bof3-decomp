#include "area135_14.h"

/* D_801F6B40 */
Callback g_AreaBlackShipWalkHandlers[2]  = {func_801F4C18, func_801F4D0C};
/* D_801F6B48 */
Callback g_AreaBlackShipLiftHandlers[9]  = {Area_BlackShipLiftRise,        Area_BlackShipCameraLowerStep, Area_BlackShipCameraLowerStep, Area_BlackShipLiftRise, Area_BlackShipLiftRise,
                                            Area_BlackShipCameraLowerStep, Area_BlackShipCameraLowerStep, Area_BlackShipLiftRise,        func_801F4E7C};
/* D_801F6B6C */
Callback g_AreaBlackShipSpawnHandlers[2] = {Area_BlackShipSpawnSearchSpot, func_801F5020};
