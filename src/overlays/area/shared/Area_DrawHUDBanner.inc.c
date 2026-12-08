/* Draws the HUD banner at (x, y) when any draw flag is set: the left and right banner sprites (4 and 5, 0x80 apart) and the title line whose offset sits at the head of the main executable's text bank. */
/* FAKE: the call-through casts pass the s16 arguments of the retail call site. needs: type for Area_DrawHUDSprite */
/* func_801F3F88 (area152), func_801F4034 (area151), func_801F40C8 (area115), func_801F40DC (area121), func_801F40F8 (area087), func_801F4188 (area104), func_801F4C28 (area088) */
MATCH void Area_DrawHUDBanner(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x, y, 4);
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x + 0x80, y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, 0));
}
