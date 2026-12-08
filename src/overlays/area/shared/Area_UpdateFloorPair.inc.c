/* Draws the two-row floor quad pair and optional sort-key extra quad for area147 and area148. */
/* func_801F313C (area147), func_801F31AC (area148) */
#define AREA_UPDATE_FLOOR_PAIR(top_z, scale_src, tile_word, extra_z_stmt, extra_quads)                                                                                                            \
    POLY_FT4* prim;                                                                                                                                                                               \
    long      depth;                                                                                                                                                                              \
    long      flag;                                                                                                                                                                               \
    s32       i;                                                                                                                                                                                  \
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
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)COORD_INT(SELF(Actor)->pos.z) - (top_z);                                                                                         \
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)COORD_INT(SELF(Actor)->pos.z);                                                                                                   \
    scale                                                 = (scale_src);                                                                                                                          \
    for (i = 0; i < 2; i++) {                                                                                                                                                                     \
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
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, \
                      &depth, &flag);                                                                                                                                                             \
        Area_ApplyTileToQuad((tile_word), prim, 1);                                                                                                                                               \
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)arg, sizeof(POLY_FT4));                                                                                          \
    }                                                                                                                                                                                             \
    if (SELF(Actor)->sort_key != 0) {                                                                                                                                                             \
        prim = GFX_CURSOR(POLY_FT4);                                                                                                                                                              \
        SetPolyFT4(prim);                                                                                                                                                                         \
        SetShadeTex(prim, 0);                                                                                                                                                                     \
        if (SELF(Actor)->direction != 0) {                                                                                                                                                        \
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = (FIX_INT(SELF(Actor)->pos.x.fixed) << 7) - 0x40C0;                                                                            \
            g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x81) << 7) | 0x40;                                                                     \
        } else {                                                                                                                                                                                  \
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x81) << 7) | 0x40;                                                                     \
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = (FIX_INT(SELF(Actor)->pos.y.fixed) << 7) - 0x40C0;                                                                            \
        }                                                                                                                                                                                         \
        extra_z_stmt;                                                                                                                                                                             \
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, \
                      &depth, &flag);                                                                                                                                                             \
        Area_ApplyTileToQuad((extra_quads)[SELF(Actor)->sort_key], prim, 1);                                                                                                                      \
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0, sizeof(POLY_FT4));                                                                                                \
    }
