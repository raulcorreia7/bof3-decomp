/* Raise the effect by 16 and draw its ground quad, semi-transparent and scaled by the height; past
 * 640 the effect moves to mode 3. Members: area104/14 Area_DrawRisingGroundQuad, area121/14 Area_DrawRisingGroundQuad;
 * verify both after a change. */
#define AREA_DRAW_RISING_GROUND_QUAD()                                                                                 \
    {                                                                                                                  \
        SVECTOR   vertex;                                                                                              \
        SVECTOR   rotation;                                                                                            \
        MATRIX    matrix;                                                                                              \
        s32       trans_flag;                                                                                          \
        s32       depth;                                                                                               \
        s32       flag;                                                                                                \
        POLY_FT4* prim;                                                                                                \
                                                                                                                       \
        COORD_INT(SELF(Actor)->pos.z) += 0x10;                                                                         \
        if (COORD_INT(SELF(Actor)->pos.z) >= 641) {                                                                    \
            SELF(Actor)->header.mode = 3;                                                                              \
        }                                                                                                              \
        if (g_AreaDrawFlags & 0x1B) {                                                                                  \
            PushMatrix();                                                                                              \
            setVector(&rotation, 0, 0, 0);                                                                             \
            setVector(&vertex, (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,                                     \
                      (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN, -COORD_INT(SELF(Actor)->pos.z) / 2);         \
            RotTransMatrix(&vertex, matrix, &trans_flag);                                                              \
            RotMatrix(&rotation, &matrix);                                                                             \
            MulMatrix2(&g_CameraMatrix, &matrix);                                                                      \
            SetRotMatrix(&matrix);                                                                                     \
            SetTransMatrix(&matrix);                                                                                   \
            prim                      = (POLY_FT4*)g_GfxPrimCursor;                                                    \
            depth                     = (COORD_INT(SELF(Actor)->pos.z) >> 7) * 10 + 16;                                \
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[0].vy = 0;                                                 \
            g_ScratchPadVectors[1].vz = g_ScratchPadVectors[1].vx = 0;                                                 \
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[2].vx = 0;                                                 \
            g_ScratchPadVectors[3].vz = g_ScratchPadVectors[3].vy = 0;                                                 \
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[0].vx = -(u16)depth;                                       \
            g_ScratchPadVectors[3].vx = g_ScratchPadVectors[2].vy = (u16)depth;                                        \
            SetPolyFT4(prim);                                                                                          \
            PSX_SET_SEMI_TRANSPARENT(prim);                                                                            \
            prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);                                         \
            prim->u0    = 224;                                                                                         \
            prim->u1    = 254;                                                                                         \
            prim->clut  = getClut(160, 483);                                                                           \
            prim->u2    = prim->u0;                                                                                    \
            prim->v0    = 48;                                                                                          \
            prim->v1    = 48;                                                                                          \
            prim->u3    = prim->u1;                                                                                    \
            prim->v2    = prim->v0 + 30;                                                                               \
            prim->v3    = prim->v2;                                                                                    \
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],                   \
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, \
                          &depth, &flag);                                                                              \
            PSX_SET_NEUTRAL_RGB(prim);                                                                                 \
            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));                 \
            PopMatrix();                                                                                               \
        }                                                                                                              \
    }
