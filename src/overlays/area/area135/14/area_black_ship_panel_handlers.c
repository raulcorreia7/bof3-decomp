#include "area135_14.h"

/* D_801F6218 */
GuestCallback g_AreaBlackShipPanelModeHandlers[6] = {
    GUEST_CELL(Area_BlackShipPanelStart), GUEST_CELL(Area_BlackShipPanelOpen),
    GUEST_CELL(Area_DrawBlackShipPanel),  GUEST_CELL(Area_DrawBlackShipPanel_801F3604),
    GUEST_CELL(Area_BlackShipPanelDraw),  GUEST_CELL(Area_BlackShipPanelClose)};
