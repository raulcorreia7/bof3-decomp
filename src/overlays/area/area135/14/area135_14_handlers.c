#include "area135_14.h"

GuestCallback D_801F61F8[2]                         = {GUEST_CELL(func_801F2CD0), GUEST_CELL(func_801F2D20)};
/* D_801F6200 */
GuestCallback g_AreaBlackShipMarkersModeHandlers[4] = {
    GUEST_CELL(Area_BlackShipMarkersPlaceFirst), GUEST_CELL(Area_BlackShipMarkersWait),
    GUEST_CELL(Area_BlackShipMarkersStart), GUEST_CELL(Area_BlackShipMarkersDraw)};
