/* func_801F347C (area152), func_801F34EC (area033), func_801F3528 (area151), func_801F35B8 (area016), func_801F35B8
   (area045), func_801F35BC (area115), func_801F35D0 (area121), func_801F35EC (area087), func_801F35F0 (area065),
   func_801F367C (area104), func_801F411C (area088) */
MATCH void Area_Update(void) {
    Actor* work;

    if (D_801454F2 == 2) {
        SELF(Actor)->header.step = 3;
    }

    work = SELF(Actor);
    Area_DrawHUD(0x10, work->screen_x);
}
