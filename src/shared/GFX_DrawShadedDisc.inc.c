/* Draws a filled disc as a fan of 32 semi-transparent Gouraud triangles around (x, y) with the given radius; the centre takes center_shade and the rim takes rim_shade. */
/* func_801F8C04 (scena03), func_801F2F04 (area032), func_801F3D90 (area108) */
MATCH void GFX_DrawShadedDisc(s16 x, s16 y, s16 radius, u8 center_shade, u8 rim_shade) {
    POLY_G3* packet;
    u16      angle;
    u16      next;
    u16      other;
    s32      scale;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    angle = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        next   = angle + 128;
        other  = (next & ANGLE_MASK);
        setXY2(packet, x, y, (s16)(x + FIXED_MUL(radius, rcos((u16)angle))),
               (s16)(y + FIXED_MUL(radius, rsin((u16)angle))));
        packet->x2 = (s16)(x + FIXED_MUL(radius, rcos((u16)other)));
        scale      = rsin((u16)other);
        setRGB0(packet, center_shade, center_shade, center_shade);
        setRGB1(packet, rim_shade, rim_shade, rim_shade);
        setRGB2(packet, rim_shade, rim_shade, rim_shade);
        packet->y2 = (s16)(y + FIXED_MUL(radius, scale));
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}
