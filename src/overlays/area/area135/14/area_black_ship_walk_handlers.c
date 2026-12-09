#include "area135_14.h"

/* D_801F6B40 */
GuestCallback g_AreaBlackShipWalkHandlers[2]  = {GUEST_CELL(func_801F4C18), GUEST_CELL(func_801F4D0C)};
/* D_801F6B48 */
GuestCallback g_AreaBlackShipLiftHandlers[9]  = {GUEST_CELL(Area_BlackShipLiftRise),
                                                 GUEST_CELL(Area_BlackShipCameraLowerStep),
                                                 GUEST_CELL(Area_BlackShipCameraLowerStep),
                                                 GUEST_CELL(Area_BlackShipLiftRise),
                                                 GUEST_CELL(Area_BlackShipLiftRise),
                                                 GUEST_CELL(Area_BlackShipCameraLowerStep),
                                                 GUEST_CELL(Area_BlackShipCameraLowerStep),
                                                 GUEST_CELL(Area_BlackShipLiftRise),
                                                 GUEST_CELL(func_801F4E7C)};
/* D_801F6B6C */
GuestCallback g_AreaBlackShipSpawnHandlers[2] = {GUEST_CELL(Area_BlackShipSpawnSearchSpot), GUEST_CELL(func_801F5020)};
