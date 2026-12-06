/* Scrolls the actor screen origin down by 0x10 and SEs 0x201 when it reaches zero. Like Actor_SlideScreenDown but with half the step. */
/* func_801F314C (area167), func_801F38A4 (area168), func_801F3078 (area169), func_801F4080 (area170), func_801F4570
   (area173), func_801F38E8 (area174) */
MATCH static void Actor_SlideScreenDown16(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y -= 0x10;
    if (work->screen_y <= 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_Update();
}
