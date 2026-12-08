/* Draws the portrait of a character id with Menu_DrawPortrait; Rei (id 4) shows portrait 0xB once the scenario id reaches 8. */
/* func_801D910C (shop/00), func_801DC604 (start/08), func_801D3664 (bate/00), func_801D460C (shisu/00) */
MATCH void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode) {
    if (((atlas_index & BYTE_MASK) == CHAR_ID_REI) && (g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA)) {
        atlas_index = 0xB;
    }
    Menu_DrawPortrait(sprite_x & HALF_MASK, sprite_y & HALF_MASK, atlas_index & BYTE_MASK, shade_mode & BYTE_MASK);
}

/* Emit a semi-transparent `LineF2` in the requested colour and tpage. */
/* func_801D36B8 (bate), func_801D4660 (shisu), func_801D9160 (shop), func_801DC658 (start) */
MATCH static void Menu_DrawTintedLine(s16 line_x0, s16 line_y0, s16 line_x1, s16 line_y1, u8 color_r, u8 color_g,
                                      u8 color_b, u8 tpage) {
    LINE_F2* prim;
    u8       color0;
    u8       color1;
    u8       color2;
    s16      x0;
    s16      y0;
    s16      x1;
    s16      y1;

    color0 = color_r;
    color1 = color_g;
    color2 = color_b;
    x0     = line_x0;
    y0     = line_y0;
    x1     = line_x1;
    y1     = line_y1;
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, tpage, FONT_TPAGE_X, FONT_TPAGE_Y));
    prim = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setRGB0(prim, color0, color1, color2);
    setXY2(prim, x0, y0, x1, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}
