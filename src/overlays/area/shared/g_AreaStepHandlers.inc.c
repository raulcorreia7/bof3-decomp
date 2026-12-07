/* The step table of the world-map screen: the slide in, the update and the banner. */
Callback g_AreaStepHandlers[4] = {Actor_SlideScreenLeft, Actor_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
