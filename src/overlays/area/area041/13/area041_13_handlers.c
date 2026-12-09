#include "area041_13.h"

GuestCallback D_801F42DC[4] = {GUEST_CELL(Area_SlideStart), GUEST_CELL(Area_SlideWait), GUEST_CELL(Area_SlideDown),
                               GUEST_CELL(Area_SlideDraw)};
/* D_801F42EC */
GuestCallback g_AreaStepHandlers[7] = {GUEST_CELL(Area_ToppleStart),     GUEST_CELL(Area_ToppleWait),
                                       GUEST_CELL(Area_ToppleShake),     GUEST_CELL(Area_ToppleWaitPush),
                                       GUEST_CELL(Area_ToppleFall),      GUEST_CELL(Area_ToppleCrash),
                                       GUEST_CELL(Area_ToppleDrawFallen)};
