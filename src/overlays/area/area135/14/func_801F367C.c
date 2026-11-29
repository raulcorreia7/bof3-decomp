#include "area135_14.h"

MATCH void func_801F367C(void) {
    if (SELF(Actor)->unk_06 != 0) {
        UI_WindowDrawPanelBox(D_801F6210, D_801F6212, D_801F6214, D_801F6216);
        Area_BlackShipPanelMessage();
    }
    Area_BlackShipPanelDrawPiece(0, 0);
    Area_BlackShipPanelDrawPiece(2, 1);
    Area_BlackShipPanelDrawPiece(3, 1);
}
