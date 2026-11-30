/* Draws one spawn slot as a 32-segment fan of semi-transparent Gouraud triangles around the projected slot
 * position; the slot's radius shrinks every frame and its centre and rim shades colour the fan. Every change must
 * keep all three members matching. */
/* Area_DrawSpawnSlot (sce15ef1, area098, area188) */
MATCH void Area_DrawSpawnSlot(AreaSpawnSlot* slot) {
    u16      size[2];
    u16      scale[2];
    DVECTOR  screen;
    POLY_G3* primitive;
    s16      radius;
    u16      angle;
    u8       core;
    u8       rim;

    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    size[0] = slot->radius;
    Game_ProjectWorldPoint(&slot->pos, size, scale);
    Camera_ProjectPoint(&slot->pos.x.fixed, &screen);
    radius = scale[0] + (g_FrameCount & 1);
    angle  = 0;
    do {
        primitive = GFX_BeginPolyG3(1);
        setXY2(primitive, screen.vx, screen.vy, screen.vx + FIXED_MUL(radius, rcos((u16)angle)), screen.vy + FIXED_MUL(radius, rsin((u16)angle)));
        angle += 128;
        primitive->x2 = screen.vx + FIXED_MUL(radius, rcos((u16)angle));
        primitive->y2 = screen.vy + FIXED_MUL(radius, rsin((u16)angle));
        core          = slot->core_shade;
        primitive->b0 = 0;
        primitive->g0 = core;
        primitive->r0 = core;
        rim           = slot->rim_shade;
        primitive->b2 = 0;
        primitive->b1 = 0;
        primitive->g2 = rim;
        primitive->r2 = rim;
        primitive->g1 = rim;
        primitive->r1 = rim;
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G3));
    } while ((u16)angle < ONE);
}
