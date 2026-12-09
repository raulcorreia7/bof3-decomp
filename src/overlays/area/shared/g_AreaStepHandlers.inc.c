/* The step table of the world-map screen: the slide in, the update and the banner. */
/* D_801F4F64 (area115), D_801F511C (area016), D_801F5290 (area065) */
GuestCallback g_AreaStepHandlers[4] = {GUEST_CELL(Area_SlideScreenLeft), GUEST_CELL(Area_SlideScreenX),
                                       GUEST_CELL(Area_Update), GUEST_CELL(Area_SlideHUDBannerLeft)};
