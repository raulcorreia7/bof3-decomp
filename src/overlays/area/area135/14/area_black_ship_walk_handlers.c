#include "area135_14.h"

Callback g_AreaBlackShipWalkHandlers[2]  = {func_801F4C18, func_801F4D0C};
Callback g_AreaBlackShipLiftHandlers[9]  = {Area_BlackShipLiftRise,        Area_BlackShipCameraLowerStep, Area_BlackShipCameraLowerStep, Area_BlackShipLiftRise, Area_BlackShipLiftRise,
                                            Area_BlackShipCameraLowerStep, Area_BlackShipCameraLowerStep, Area_BlackShipLiftRise,        func_801F4E7C};
Callback g_AreaBlackShipSpawnHandlers[2] = {Area_BlackShipSpawnSearchSpot, func_801F5020};
