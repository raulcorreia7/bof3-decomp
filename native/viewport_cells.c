#include "platform/config.h"

#if !TARGET_PSX && defined(DECOMP_FEATURE_WIDESCREEN) && DECOMP_FEATURE_WIDESCREEN

  #include "engine/slus/slus.h"
  #include "hooks/runtime.h"
  #include "hooks/viewport.h"
  #include "platform/platform.h"

u32             g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];
u16             g_AreaWsCellPacketCount;
static POLY_FT4 s_AreaWsExtPrims[VIEWPORT_EXT_CELL_CAPACITY][GFX_BUFFER_COUNT];
static u8*      s_AreaWsExtRecords[AREA_CELL_GRID_ROWS][VIEWPORT_EXT_SLICE_CAPACITY];
static u16      s_AreaWsExtRecordCounts[AREA_CELL_GRID_ROWS];
static u32      s_AreaWsCacheGen;

typedef struct ViewportRingExtents {
    AreaMapBundle* bundle;
    s32            margin;
    int            rotated;
    s32            active_inset;
    s32            pad_c;
    s32            pad_r;
} ViewportRingExtents;

PORT_HELPER void Viewport_InvalidateCellCache(void) {
    s_AreaWsCacheGen++;
}

PORT_HELPER POLY_FT4 (*Area_GetExtendedPrims(void)) [GFX_BUFFER_COUNT] { return s_AreaWsExtPrims; }

PORT_HELPER static int Viewport_ComputeRingExtents(ViewportRingExtents* out) {
    s32 zoom_pad;

    out->margin  = VIEWPORT_MAX_MARGIN();
    out->rotated = (g_AreaCameraAngle.vz != ANGLE_45) || (g_AreaCameraAngle.vx != VIEWPORT_CAMERA_DEFAULT_PITCH);
    if (out->margin <= 0 && !out->rotated) {
        return 0;
    }
    out->bundle = AREA_MAP_BUNDLE;
    if (out->bundle == NULL || out->bundle->width <= 2 || out->bundle->height <= 2 ||
        g_GameArea.area_id == AREA_ID_DESERT_OF_DEATH_MAP) {
        return 0;
    }
    out->active_inset = VIEWPORT_RING_INSET(g_AreaRingInset);
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        out->active_inset = MaxS32(out->active_inset - 2, 0);
    }
    out->active_inset = MaxS32(out->active_inset, 0);
    zoom_pad          = (g_AreaCameraOffsetZ > 0) ? (g_AreaCameraOffsetZ / VIEWPORT_ZOOM_PAD_DIV) : 0;
    out->pad_c        = MinS32(DecompWs_ExtPadCols(out->margin, out->rotated) + zoom_pad, VIEWPORT_EXT_MAX_PAD_COLS);
    out->pad_r = MinS32(DecompWs_ExtPadRows(out->margin, out->rotated) + zoom_pad * 2, VIEWPORT_EXT_MAX_PAD_ROWS);
    return 1;
}

PORT_HELPER static inline void Viewport_LinkPacket(s32 row, s32 list, void* pkt) {
    setaddr(g_AreaCellPacketLists[row][list].tail, pkt);
    g_AreaCellPacketLists[row][list].tail = (P_TAG*)pkt;
}

PORT_HELPER void Area_CellDrawExtendedRing(void) {
    ViewportRingExtents ext;
    s32                 origin_x;
    s32                 origin_y;
    s32                 bank;
    s32                 width;
    s32                 height;
    s32                 ext_count;
    s32                 px;
    s32                 py;
    s16*                screen_xy;

    if (!Viewport_ComputeRingExtents(&ext)) {
        return;
    }
    width     = ext.bundle->width;
    height    = ext.bundle->height;
    origin_x  = g_AreaMap.tile_origin_x;
    origin_y  = g_AreaMap.tile_origin_y;
    bank      = g_GfxBufferIndex;
    screen_xy = g_ScratchPad.screen;
    ext_count = 0;
    {
        const s32 cull_left  = HOOK_VIEWPORT_LEFT();
        const s32 cull_right = HOOK_VIEWPORT_RIGHT();

        for (px = -ext.pad_r; px <= VIEWPORT_CELL_LAST_SLICE + ext.pad_r; px++) {
            s32 clamped_row = ClampS32(px, 0, AREA_CELL_GRID_ROWS - 2);
            for (py = -ext.pad_c; py < AREA_CELL_GRID_COLS + ext.pad_c; py++) {
                s32       tile_x;
                s32       tile_y;
                u16       tile;
                s8*       heights;
                s8*       next_row_heights;
                u32*      entry;
                u32       tile_word;
                u32       east_word;
                u32       south_word;
                s32       flags;
                s32       has_east;
                s32       has_south;
                s32       corner_x;
                s32       corner_y;
                s32       sz;
                s32       sz1;
                s32       sz2;
                s32       sz3;
                POLY_FT4* top_prim;
                POLY_FT4* wall_prim;

                if (DecompWs_InMainRingCell(px, py, g_AreaMap.grid_row, ext.active_inset)) {
                    continue;
                }
                tile_x = DecompWs_ExtTileX(origin_x, px, py);
                tile_y = DecompWs_ExtTileY(origin_y, px, py);
                if (tile_x <= 0 || tile_x >= width - 1 || tile_y <= 0 || tile_y >= height - 1) {
                    g_AreaBackdropFlags |= 1;
                    continue;
                }
                tile = AREA_MAP_GRID[tile_x + tile_y * width];
                if (tile == 0) {
                    g_AreaBackdropFlags |= 1;
                    continue;
                }
                if (ext_count + 3 > VIEWPORT_EXT_CELL_CAPACITY) {
                    return;
                }
                heights                   = (s8*)AREA_MAP_CELLS + tile_y * width * 4 + tile_x * 4;
                g_ScratchPadVectors[0].vx = (tile_x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                g_ScratchPadVectors[0].vy = (tile_y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                g_ScratchPadVectors[0].vz = -(heights[0] * 0x10);
                gte_ldv0(&g_ScratchPadVectors[0]);
                gte_rtps();
                gte_stsz(&sz);
                gte_stsxy(screen_xy);
                if (sz <= 16 ||
                    DecompWs_OutsideCellEx(screen_xy[0], cull_left, cull_right, SCREEN_WIDTH, ext.rotated) ||
                    VIEWPORT_CELL_CULL_Y(screen_xy[1])) {
                    continue;
                }

                top_prim = &s_AreaWsExtPrims[ext_count++][bank];
                SetPolyFT4(top_prim);
                SetShadeTex(top_prim, 0);
                entry     = &AREA_MAP_TILES[tile];
                tile_word = *entry++;
                flags     = ((tile_word & 0x40000000) >> 15) | (tile_word & 0x4000);
                Area_ApplyTileToQuad(tile_word, top_prim, 1);

                next_row_heights = heights + width * 4;
                south_word       = 0;
                has_south        = (next_row_heights[0] < heights[2]) | (next_row_heights[1] < heights[3]);
                if (has_south) {
                    south_word = *entry++;
                    flags |= (south_word & 0x40000000) >> 18;
                }
                east_word = 0;
                has_east  = (heights[4] < heights[1]) | (heights[6] < heights[3]);
                if (has_east) {
                    east_word = *entry;
                    if (east_word != 0) {
                        flags |= (east_word & 0x40000000) >> 17;
                    } else {
                        has_east = 0;
                    }
                }

                LOWU(top_prim->x0) = LOWU(*screen_xy);
                corner_x           = g_ScratchPadVectors[0].vx;
                corner_y           = g_ScratchPadVectors[0].vy;
                setVector(&g_ScratchPadVectors[1], corner_x + 0x80, corner_y, -(heights[1] * 0x10));
                setVector(&g_ScratchPadVectors[2], corner_x, corner_y + 0x80, -(heights[2] * 0x10));
                setVector(&g_ScratchPadVectors[3], corner_x + 0x80, corner_y + 0x80, -(heights[3] * 0x10));
                gte_ldv3c(&g_ScratchPadVectors[1]);
                gte_rtpt();
                gte_stsz3(&sz1, &sz2, &sz3);
                if (sz1 <= 16 || sz2 <= 16 || sz3 <= 16) {
                    ext_count--;
                    continue;
                }
                gte_stsxy3((s32*)&top_prim->x1, (s32*)&top_prim->x2, (s32*)&top_prim->x3);

                if (flags & 0x8000) {
                    if (flags & 0x4000) {
                        Viewport_LinkPacket((clamped_row != 0) ? clamped_row - 1 : 0, bank, top_prim);
                    } else {
                        Viewport_LinkPacket(clamped_row, bank + 2, top_prim);
                    }
                } else {
                    Viewport_LinkPacket(clamped_row, bank, top_prim);
                }

                if (has_east) {
                    s32 east_x = (tile_x << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
                    s32 wall_y = Shl32(tile_y - 0x80, 7);
                    s8* eh     = heights + 4;
                    wall_prim  = &s_AreaWsExtPrims[ext_count++][bank];
                    SetPolyFT4(wall_prim);
                    SetShadeTex(wall_prim, 0);
                    Area_ApplyTileToQuad(east_word, wall_prim, 1);
                    LOWU(wall_prim->x0)       = LOWU(top_prim->x3);
                    LOWU(wall_prim->x1)       = LOWU(top_prim->x1);
                    g_ScratchPadVectors[0].vx = east_x;
                    g_ScratchPadVectors[0].vy = wall_y - AREA_CELL_HALF;
                    g_ScratchPadVectors[0].vz = -(eh[0] * 0x10);
                    setVector(&g_ScratchPadVectors[1], east_x, wall_y + AREA_CELL_HALF, -(eh[2] * 0x10));
                    gte_ldv3c(&g_ScratchPadVectors[0]);
                    gte_rtpt();
                    gte_stsz3(&sz1, &sz2, &sz3);
                    if (sz1 > 16 && sz2 > 16) {
                        Viewport_LinkPacket(clamped_row, bank + (((flags >> 0xC) & 2) ^ 2), wall_prim);
                        gte_stsxy3((s32*)&wall_prim->x3, (s32*)&wall_prim->x2, (s32*)screen_xy);
                    } else {
                        ext_count--;
                    }
                }

                if (has_south) {
                    s32 south_y = (tile_y << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
                    s32 wall_x  = Shl32(tile_x - 0x80, 7);
                    s8* sh      = next_row_heights;
                    wall_prim   = &s_AreaWsExtPrims[ext_count++][bank];
                    SetPolyFT4(wall_prim);
                    SetShadeTex(wall_prim, 0);
                    Area_ApplyTileToQuad(south_word, wall_prim, 1);
                    LOWU(wall_prim->x0)       = LOWU(top_prim->x2);
                    LOWU(wall_prim->x1)       = LOWU(top_prim->x3);
                    g_ScratchPadVectors[0].vx = wall_x - AREA_CELL_HALF;
                    g_ScratchPadVectors[0].vy = south_y;
                    g_ScratchPadVectors[0].vz = -(sh[0] * 0x10);
                    setVector(&g_ScratchPadVectors[1], wall_x + AREA_CELL_HALF, south_y, -(sh[1] * 0x10));
                    gte_ldv3c(&g_ScratchPadVectors[0]);
                    gte_rtpt();
                    gte_stsz3(&sz1, &sz2, &sz3);
                    if (sz1 > 16 && sz2 > 16) {
                        Viewport_LinkPacket(clamped_row, bank + (((flags >> 0xB) & 2) ^ 2), wall_prim);
                        gte_stsxy3((s32*)&wall_prim->x2, (s32*)&wall_prim->x3, (s32*)screen_xy);
                    } else {
                        ext_count--;
                    }
                }
            }
        }
    }
}

PORT_HELPER static void Area_DrawCellRecordCommands(u8* record) {
    s32 cell_words = ((AreaMapCellHeader*)record)->words_02;
    s32 cell_x     = ((AreaMapCellHeader*)record)->x_01;
    s32 cell_y     = ((AreaMapCellHeader*)record)->y_00;
    u8* end        = record + cell_words * 4;
    u8* cmd        = record + 4;

    while (cmd + 4 <= end) {
        CellDrawCallback draw;
        s32              step_bytes;

        if (cmd[2] == 0) {
            break;
        }
        step_bytes = cmd[2] * 4;
        if (step_bytes > (s32)(end - cmd)) {
            break;
        }
        if (cmd[3] < AREA_CELL_DRAW_HANDLER_COUNT) {
            draw = g_AreaCellDrawHandlers[cmd[3]];
            HOOK_BEGIN_FIELD_MODEL(cmd);
            draw((draw == Area_DrawCellPlume) ? NULL : cmd, cell_x, cell_y);
            HOOK_END_FIELD_DRAW();
        }
        cmd += step_bytes;
    }
}

PORT_HELPER void Area_PrepareExtendedRecords(void) {
    static AreaMapBundle* s_cached_bundle   = NULL;
    static u32            s_cached_offset   = 0;
    static s32            s_cached_origin_x = 0;
    static s32            s_cached_origin_y = 0;
    static s32            s_cached_grid_row = 0;
    static s32            s_cached_inset    = 0;
    static s32            s_cached_pad_r    = 0;
    static s32            s_cached_pad_c    = 0;
    static s32            s_cached_margin   = 0;
    static int            s_cached_rotated  = 0;
    static u16            s_cached_area_id  = 0;
    static u32            s_cached_gen      = 0;
    static int            s_cache_valid     = 0;
    ViewportRingExtents   ext;
    s32                   origin_x;
    s32                   origin_y;
    s32                   i;
    u8*                   record;

    if (!Viewport_ComputeRingExtents(&ext)) {
        if (s_cache_valid) {
            for (i = 0; i < AREA_CELL_GRID_ROWS; i++) {
                s_AreaWsExtRecordCounts[i] = 0;
            }
            s_cache_valid = 0;
        }
        return;
    }
    origin_x = g_AreaMap.tile_origin_x;
    origin_y = g_AreaMap.tile_origin_y;
    if (s_cache_valid && s_cached_gen == s_AreaWsCacheGen && s_cached_bundle == ext.bundle &&
        s_cached_offset == g_AreaMapBundle.cell_record_offset && s_cached_origin_x == origin_x &&
        s_cached_origin_y == origin_y && s_cached_grid_row == g_AreaMap.grid_row &&
        s_cached_inset == ext.active_inset && s_cached_pad_r == ext.pad_r && s_cached_pad_c == ext.pad_c &&
        s_cached_margin == ext.margin && s_cached_rotated == ext.rotated && s_cached_area_id == g_GameArea.area_id) {
        return;
    }
    for (i = 0; i < AREA_CELL_GRID_ROWS; i++) {
        s_AreaWsExtRecordCounts[i] = 0;
    }
    s_cached_bundle   = ext.bundle;
    s_cached_offset   = g_AreaMapBundle.cell_record_offset;
    s_cached_origin_x = origin_x;
    s_cached_origin_y = origin_y;
    s_cached_grid_row = g_AreaMap.grid_row;
    s_cached_inset    = ext.active_inset;
    s_cached_pad_r    = ext.pad_r;
    s_cached_pad_c    = ext.pad_c;
    s_cached_margin   = ext.margin;
    s_cached_rotated  = ext.rotated;
    s_cached_area_id  = g_GameArea.area_id;
    s_cached_gen      = s_AreaWsCacheGen;
    s_cache_valid     = 1;
    record            = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4;
    while (*(u32*)record != 0) {
        s32 cell_words = ((AreaMapCellHeader*)record)->words_02;
        s32 cell_x     = ((AreaMapCellHeader*)record)->x_01;
        s32 cell_y     = ((AreaMapCellHeader*)record)->y_00;
        s32 dx         = cell_x - origin_x;
        s32 dy         = cell_y - origin_y;
        s32 raw_row    = dx + dy;
        s32 col        = DecompWs_FloorDiv2(dx - dy);
        u8* end        = record + cell_words * 4;

        if (cell_words <= 0) {
            break;
        }
        if (raw_row >= -ext.pad_r && raw_row <= VIEWPORT_CELL_LAST_SLICE + ext.pad_r && col >= -ext.pad_c &&
            col <= VIEWPORT_CELL_MAX_COL + ext.pad_c &&
            !DecompWs_InMainRingCell(raw_row, col, g_AreaMap.grid_row, ext.active_inset)) {
            s32 slice = ClampS32(raw_row, 0, VIEWPORT_CELL_MAX_DRAW_ROW);
            u16 n     = s_AreaWsExtRecordCounts[slice];
            if (n < VIEWPORT_EXT_SLICE_CAPACITY) {
                s_AreaWsExtRecords[slice][n]   = record;
                s_AreaWsExtRecordCounts[slice] = (u16)(n + 1u);
            }
        }
        record = end;
    }
}

PORT_HELPER void Area_DrawExtendedRecordsSlice(s32 scene) {
    u16 i;
    u16 count;

    if (scene < 0 || scene >= AREA_CELL_GRID_ROWS) {
        return;
    }
    count = s_AreaWsExtRecordCounts[scene];
    for (i = 0; i < count; i++) {
        Area_DrawCellRecordCommands(s_AreaWsExtRecords[scene][i]);
    }
}

PORT_HELPER void Area_DrawExtendedRecords(void) {
    s32 slice;

    Area_PrepareExtendedRecords();
    for (slice = 0; slice < VIEWPORT_CELL_LAST_SLICE; slice++) {
        Area_DrawExtendedRecordsSlice(slice);
    }
}

#else
typedef int bof3_viewport_cells_empty_tu;
#endif
