/* Draws one sprite at (x, y) from the four-byte (w, h, u0, v0) cell that sprite_id selects in AREA_HUD_SPRITE_CELLS. */
MATCH void Area_DrawHUDSprite(s32 x, s32 y, u32 sprite_id) {
    SPRT* sprt;
    s32   tpage;
    s32   index;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 768, 256);
    GFX_AddDrawMode(tpage);

    sprt = GFX_BeginSprite(x, y, WORLD_SPRITE_CLUT);

    index = (sprite_id & BYTE_MASK) << 2;
    setWH(sprt, AREA_HUD_SPRITE_CELLS[index], AREA_HUD_SPRITE_CELLS[index + 1]);
    setUV0(sprt, AREA_HUD_SPRITE_CELLS[index + 2], AREA_HUD_SPRITE_CELLS[index + 3]);

    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}
