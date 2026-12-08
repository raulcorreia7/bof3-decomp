/* Draws the two-row terrain-sampled floor quad pair for area167 and area168. */
/* func_801F31BC (area167), func_801F3914 (area168) */
#define AREA_UPDATE_TERRAIN_PAIR(scale_src, init_z_stmt)                                                                                                                                          \
    POLY_FT4* prim;                                                                                                                                                                               \
    long      depth;                                                                                                                                                                              \
    long      flag;                                                                                                                                                                               \
    s32       i;                                                                                                                                                                                  \
    s32       y;                                                                                                                                                                                  \
    s32       x;                                                                                                                                                                                  \
    s32       y1;                                                                                                                                                                                 \
    s32       x1;                                                                                                                                                                                 \
    s8        bias;                                                                                                                                                                               \
    s16       product;                                                                                                                                                                            \
    s16       offset;                                                                                                                                                                             \
    s16       corner;                                                                                                                                                                             \
    u8*       scale;                                                                                                                                                                              \
    s32       edge_x;                                                                                                                                                                             \
    s32       edge_y;                                                                                                                                                                             \
    if (SELF(Actor)->direction != 0) {                                                                                                                                                            \
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;                 \
    } else {                                                                                                                                                                                      \
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;                 \
    }                                                                                                                                                                                             \
    init_z_stmt;                                                                                                                                                                                  \
    scale = (scale_src);                                                                                                                                                                          \
    for (i = 0; i < 2; i++) {                                                                                                                                                                     \
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);                                                                                       \
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -1, sizeof(DR_MODE));                                                                                                \
        prim = GFX_CURSOR(POLY_FT4);                                                                                                                                                              \
        SetPolyFT4(prim);                                                                                                                                                                         \
        SetShadeTex(prim, 0);                                                                                                                                                                     \
        if (SELF(Actor)->direction != 0) {                                                                                                                                                        \
            edge_x                    = i - 0x80;                                                                                                                                                 \
            bias                      = scale[i];                                                                                                                                                 \
            product                   = SELF(Actor)->screen_y * bias;                                                                                                                             \
            offset                    = product + 0x40;                                                                                                                                           \
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) + edge_x) << 7) - offset;                                                                 \
            bias                                                  = scale[i];                                                                                                                     \
            product                                               = SELF(Actor)->screen_y * bias;                                                                                                 \
            offset                                                = product - 0x40;                                                                                                               \
            g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) + edge_x) << 7) - offset;                                                                 \
        } else {                                                                                                                                                                                  \
            edge_y  = i + 0x7F;                                                                                                                                                                   \
            bias    = scale[i];                                                                                                                                                                   \
            product = SELF(Actor)->screen_y * bias;                                                                                                                                               \
            offset  = product + 0x40;                                                                                                                                                             \
            corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - edge_y) << 7);                                                                                                                        \
            corner += offset;                                                                                                                                                                     \
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = corner;                                                                                                                       \
            bias                                                  = scale[i];                                                                                                                     \
            product                                               = SELF(Actor)->screen_y * bias;                                                                                                 \
            offset                                                = product - 0x40;                                                                                                               \
            corner                                                = ((FIX_INT(SELF(Actor)->pos.y.fixed) - edge_y) << 7);                                                                          \
            corner += offset;                                                                                                                                                                     \
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = corner;                                                                                                                       \
        }                                                                                                                                                                                         \
        x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;                                                                                                                    \
        y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;                                                                                                                    \
        g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z) - 0x180;                                                                                    \
        g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z);                                                                                            \
        x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;                                                                                                                    \
        y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;                                                                                                                    \
        g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z) - 0x180;                                                                                  \
        g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z);                                                                                          \
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, \
                      &depth, &flag);                                                                                                                                                             \
        Area_ApplyTileToQuad((SELF(Actor)->direction << 21) | (SELF(Actor)->gravity + i), prim, 1);                                                                                               \
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -1, sizeof(POLY_FT4));                                                                                               \
    }
