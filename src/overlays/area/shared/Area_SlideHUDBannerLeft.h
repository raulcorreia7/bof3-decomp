/* Slides the banner x coordinate sixteen pixels left per frame and clears
 * the handler index off the left edge; with screen mode 2 it holds state 1,
 * and draws HUD record 0x10 at the banner x coordinate.
 */
/* func_801F360C (area115), func_801F3620 (area121), func_801F416C * (area088), func_801F363C (area087),
   func_801F3578 (area151), func_801F36CC (area104) */
MATCH void Area_SlideHUDBannerLeft(void) {
    Actor* work;
    s16    origin_x;
    u8     mode;

    work           = SELF(Actor);
    origin_x       = work->screen_x - 0x10;
    work->screen_x = origin_x;
    if (origin_x < -47) {
        work->header.step = 0;
    }

    if (D_801454F2 != 2) {
        mode              = 1;
        work              = SELF(Actor);
        work->header.step = mode;
    }

    Area_DrawHUD(0x10, SELF(Actor)->screen_x);
}
