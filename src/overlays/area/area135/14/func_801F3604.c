#include "area135_14.h"

MATCH void func_801F3604(void) {
    if (SELF(Actor)->unk_06 != 0) {
        UI_WindowDrawPanelBox(D_801F6210, D_801F6212, D_801F6214, D_801F6216);
        Area_BlackShipPanelMessage();
    }
    Area_BlackShipPanelDrawPiece(1, 0);
    Area_BlackShipPanelDrawPiece(2, 2);
}
