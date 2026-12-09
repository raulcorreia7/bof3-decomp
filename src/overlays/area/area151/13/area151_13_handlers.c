#include "area151_13.h"

GuestCallback D_801F542C[5]            = {GUEST_CELL(Area_WorldMapStartScene), GUEST_CELL(func_801F305C),
                                          GUEST_CELL(Area_WidenActor), GUEST_CELL(Area_RequestRestartOnEntryChange),
                                          GUEST_CELL(Area_ActorZoomOut)};
/* D_801F5440 */
GuestCallback g_AreaModeHandlers[2]    = {GUEST_CELL(Area_ActorNextStep), GUEST_CELL(Area_UpdateHUD)};
/* D_801F5448 */
GuestCallback g_AreaStepHandlers[4]    = {GUEST_CELL(Area_SlideScreenLeft), GUEST_CELL(Area_SlideScreenX),
                                          GUEST_CELL(Area_Update), GUEST_CELL(Area_SlideHUDBannerLeft)};
/* D_801F5458 */
GuestCallback g_AreaSubStepHandlers[4] = {GUEST_CELL(Area_SetScreenBottom), GUEST_CELL(Area_RaiseHUDBanner),
                                          GUEST_CELL(Area_CountHUDBannerHold), GUEST_CELL(Area_StepHUDBannerDown)};
