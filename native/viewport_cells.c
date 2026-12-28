#include "platform/config.h"

#if !TARGET_PSX && defined(DECOMP_FEATURE_WIDESCREEN) && DECOMP_FEATURE_WIDESCREEN

  #include "engine/slus/slus.h"
  #include "hooks/runtime.h"
  #include "hooks/viewport.h"
  #include "platform/platform.h"

u32             g_AreaWsCellPackets[VIEWPORT_CELL_CAPACITY];
u16             g_AreaWsCellPacketCount;
static POLY_FT4 s_AreaWsExtPrims[VIEWPORT_EXT_CELL_CAPACITY][GFX_BUFFER_COUNT];

/* A map command may have several placements. The guest record stays untouched,
 * retaining its scene condition, vertex order, CLUT and blend mode. */
typedef struct ViewportRecord {
    u32 offset;
    s16 column;
    s16 row;
} ViewportRecord;

static ViewportRecord s_AreaWsExtRecords[AREA_CELL_GRID_ROWS][VIEWPORT_EXT_SLICE_CAPACITY];
static u16            s_AreaWsExtRecordCounts[AREA_CELL_GRID_ROWS];
static u32            s_AreaWsCacheGen;

/* Zig's moving wave patch updates neighbouring corners independently. A wide camera
 * sees the accumulated height discontinuities and can look beyond the painted ocean.
 * The drawing mesh shares one crest per column without changing the map or ship. */
enum {
    ZIG_MAP_W          = 80,
    ZIG_MAP_H          = 52,
    ZIG_SEA_LAST       = 50,
    SEA_REPEAT         = 4,
    ZIG_SEA_FIRST_TILE = 68,
    ZIG_SEA_LAST_TILE  = 71,
    KOMBINAT_SEA_CAP   = 492
};

static AreaCellCorners s_ZigSurface[ZIG_MAP_H * ZIG_MAP_W];

SEAM_HELPER static int Viewport_WideSea(void) {
    return g_GameArea.area_id == AREA_ID_ZIG_BOAT_ARRIVAL && VIEWPORT_MAX_MARGIN() > 0 &&
           AREA_MAP_BUNDLE->width == ZIG_MAP_W && AREA_MAP_BUNDLE->height == ZIG_MAP_H;
}

SEAM_HELPER static int Viewport_OceanTile(u16 tile) {
    return tile >= ZIG_SEA_FIRST_TILE && tile <= ZIG_SEA_LAST_TILE;
}

SEAM_HELPER void* Viewport_RingSurface(void) {
    const AreaCellCorners* row;
    s8                     crest[ZIG_SEA_LAST + 2];
    s32                    x;
    s32                    y;

    if (!Viewport_WideSea()) {
        return AREA_MAP_CELLS;
    }
    memcpy(s_ZigSurface, AREA_MAP_CELLS, sizeof(s_ZigSurface));
    row = AREA_MAP_CELLS + ClampS32(COORD_INT(g_AreaCamera.scroll_y), 1, ZIG_SEA_LAST) * ZIG_MAP_W;
    for (x = 1; x <= ZIG_SEA_LAST; x++) {
        crest[x] = row[x].corner_height[0];
    }
    crest[ZIG_SEA_LAST + 1] = 0;
    for (y = 1; y <= ZIG_SEA_LAST; y++) {
        for (x = 1; x <= ZIG_SEA_LAST; x++) {
            s8* c = s_ZigSurface[y * ZIG_MAP_W + x].corner_height;
            if (Viewport_OceanTile(AREA_MAP_GRID_ROW(y)[x])) {
                c[0] = c[2] = crest[x];
                c[1] = c[3] = crest[x + 1];
            }
        }
    }
    return s_ZigSurface;
}

/* A swatch points to one complete repeat of the local painted sea. Keeping
 * the map phase preserves the artist's tile order and animated CLUT. */
typedef struct ViewportSea {
    u16 area;
    u8  width;
    u8  height;
    u8  source_x;
    u8  source_y;
    s8  level;
    s8  void_level;
    u8  min_x;
    u8  min_y;
    u8  end_y;
} ViewportSea;

/* Level describes the water, void_level describes the unused cells past its
 * edge. The Mariner's hut has a raised sea over unpainted zero-height cells.
 * Zero min_x/min_y admits the extended negative half of the same plane. */
static const ViewportSea s_SeaSwatches[] = {
    {AREA_ID_ZIG_BOAT,              80,  100, 67,  26, 0,   0,   0,  0, 64},
    {AREA_ID_ADULT_CAMP,            80,  100, 67,  26, 0,   0,   0,  0, 64},
    {AREA_ID_BOAT_FROM_JUNK_TOWN,   100, 80,  96,  0,  0,   0,   0,  0, 64},
    {AREA_ID_BOAT_AFTER_BLACK_SHIP, 80,  100, 73,  17, 0,   0,   0,  0, 64},
    {AREA_ID_KOMBINAT,              100, 80,  59,  42, 8,   8,   38, 0, 80},
    {AREA_ID_TIDAL_CAVES_OUTSIDE,   100, 80,  69,  1,  -32, -32, 73, 1, 59},
    {AREA_ID_RHAPALA_ENTRANCE,      94,  85,  48,  44, 0,   0,   51, 1, 66},
    {AREA_ID_BEYD_TRAINING,         94,  85,  48,  44, 0,   0,   51, 1, 66},
    {AREA_ID_LEGENDARY_MARINER_HUT, 80,  60,  46,  2,  8,   0,   50, 2, 46},
    {AREA_ID_KOMBINAT_ARRIVAL,      120, 60,  116, 0,  0,   0,   0,  0, 60},
};

SEAM_HELPER static int Viewport_FlatCell(s32 x, s32 y, s8 level) {
    const s8* cell = AREA_MAP_CELLS[y * AREA_MAP_BUNDLE->width + x].corner_height;
    return cell[0] == level && cell[1] == level && cell[2] == level && cell[3] == level;
}

SEAM_HELPER static const ViewportSea* Viewport_OpenWater(s32 margin) {
    u32 i;

    if (margin > 0) {
        for (i = 0; i < sizeof(s_SeaSwatches) / sizeof(s_SeaSwatches[0]); ++i) {
            const ViewportSea* sea = &s_SeaSwatches[i];
            if (sea->area == g_GameArea.area_id && sea->width == AREA_MAP_BUNDLE->width &&
                sea->height == AREA_MAP_BUNDLE->height) {
                /* The ship interiors occupy a different island in the map bundle. */
                if (!sea->min_x && COORD_INT(g_AreaCamera.scroll_y) >= sea->end_y) {
                    return NULL;
                }
                return sea;
            }
        }
    }
    return NULL;
}

SEAM_HELPER static s32 Viewport_RepeatCoord(s32 at, s32 source) {
    return source + (s32)((u32)(at - source) % SEA_REPEAT);
}

/* Only empty sea beyond a known coast may be extended. The ship, pier, cave
 * ledges, and every existing tile keep their own heights and material. */
SEAM_HELPER static u16 Viewport_SeaTile(const ViewportSea* sea, s32 x, s32 y) {
    s32 source_x;
    s32 source_y;

    if ((sea->min_x && x < sea->min_x) || (sea->min_y && y < sea->min_y) || y >= sea->end_y) {
        return 0;
    }
    if (sea->area == AREA_ID_KOMBINAT && x < 41 && y < 48) {
        return 0;
    }
    if ((u32)x < sea->width && (u32)y < sea->height) {
        const s32 code = Area_CellGetCode(x, y);
        if ((code != AREA_CELL_BLOCKED_40 && code != AREA_CELL_SOLID) || !Viewport_FlatCell(x, y, sea->void_level)) {
            return 0;
        }
    }
    /* The north side of the Kombinat wharf starts half a repeat later. */
    if (sea->area == AREA_ID_KOMBINAT && x < 45 && y < 48) {
        x += SEA_REPEAT / 2;
    }
    source_x = Viewport_RepeatCoord(x, sea->source_x);
    source_y = Viewport_RepeatCoord(y, sea->source_y);
    /* Palette and tile numbers need not be consecutive, even on disc. */
    if (Area_CellGetCode(source_x, source_y) != AREA_CELL_BLOCKED_40 ||
        !Viewport_FlatCell(source_x, source_y, sea->level)) {
        return 0;
    }
    return AREA_MAP_GRID_ROW(source_y)[source_x];
}

typedef struct ViewportRingExtents {
    AreaMapBundle* bundle;
    s32            margin;
    int            rotated;
    s32            active_inset;
    s32            pad_c;
    s32            pad_r;
} ViewportRingExtents;

SEAM_HELPER void Viewport_InvalidateCellCache(void) {
    s_AreaWsCacheGen++;
}

SEAM_HELPER POLY_FT4 (*Area_GetExtendedPrims(void)) [GFX_BUFFER_COUNT] { return s_AreaWsExtPrims; }

SEAM_HELPER static int Viewport_ComputeRingExtents(ViewportRingExtents* out) {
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

SEAM_HELPER static inline void Viewport_LinkPacket(s32 row, s32 list, void* pkt) {
    setaddr(g_AreaCellPacketLists[row][list].tail, pkt);
    g_AreaCellPacketLists[row][list].tail = (P_TAG*)pkt;
}

/* Yraall, Rhapala and Dauna share a 30 by 70 fishing surface with a one-cell
 * sentinel border. Continue the painted rim at its exact edge heights. */
enum {
    FISH_LAST_COL  = 30,
    FISH_LAST_ROW  = 70,
    FISH_INNER_COL = 2,
    FISH_BANK_ROW  = 66,
    FISH_FLIP_V    = 1u << 17,
    FISH_WATER_END = 63,
    /* The 4:1 survey reaches x=-7.56 and y=-1.58. One extra pair
     * per edge covers subpixel projection and the outer guard. */
    FISH_WEST      = -10,
    FISH_NORTH     = -4
};

SEAM_HELPER static int Viewport_FishingPond(const ViewportRingExtents* ext) {
    return ext->margin > 0 && ext->bundle->width == FISH_LAST_COL + 2 && ext->bundle->height == FISH_LAST_ROW + 2 &&
           (g_GameArea.area_id == AREA_ID_FISHING_YRAAL || g_GameArea.area_id == AREA_ID_FISHING_RHAPALA ||
            g_GameArea.area_id == AREA_ID_FISHING_DAUNA);
}

SEAM_HELPER static u16 Viewport_FishingTile(s32 tile_x, s32 tile_y, s8* out_corners) {
    const s32 x      = ClampS32(tile_x, 1, FISH_LAST_COL);
    const s32 y      = ClampS32(tile_y, 1, FISH_LAST_ROW);
    const s32 left   = tile_x > FISH_LAST_COL;
    const s32 right  = tile_x > 0;
    const s32 top    = tile_y > FISH_LAST_ROW ? 2 : 0;
    const s32 bottom = tile_y > 0 ? 2 : 0;
    const s8* edge   = AREA_MAP_CELLS[y * AREA_MAP_BUNDLE->width + x].corner_height;
    out_corners[0]   = edge[top + left];
    out_corners[1]   = edge[top + right];
    out_corners[2]   = edge[bottom + left];
    out_corners[3]   = edge[bottom + right];
    if (tile_y > FISH_LAST_ROW) {
        /* Reflect only the bank. The waterline must not repeat behind the player. */
        const s32 row = MaxS32(FISH_BANK_ROW, FISH_LAST_ROW * 2 + 1 - tile_y);
        return AREA_MAP_GRID_ROW(row)[MaxS32(x, FISH_INNER_COL)];
    }
    return AREA_MAP_GRID_ROW(y)[tile_x <= 0 ? FISH_INNER_COL : x];
}

/* The Dolphin map paints the whole Faerie Village beach. The ten later
 * village stages keep the same slope and texture sheet, but their ground
 * grid and translucent wave records both stop at the old camera edge. */
enum {
    VILLAGE_WATER_EDGE  = 42,
    VILLAGE_WATER_LAST  = 54,
    VILLAGE_SHORE_LEFT  = 10,
    VILLAGE_SHORE_RIGHT = 76,
    VILLAGE_SLOPE_ROWS  = 4,
    VILLAGE_DEEP_TILE   = 226,
    VILLAGE_TILE_MASK   = 255
};

SEAM_HELPER static int Viewport_VillageShore(const ViewportRingExtents* ext) {
    return ext->margin > 0 && g_GameArea.area_id >= AREA_ID_FAIRY_VILLAGE_176 &&
           g_GameArea.area_id <= AREA_ID_FAIRY_VILLAGE_185 && ext->bundle->width == 80 && ext->bundle->height == 100;
}

SEAM_HELPER static u16 Viewport_VillageFloor(s32 x, s32 y) {
    if (x < VILLAGE_SHORE_LEFT || x > VILLAGE_SHORE_RIGHT || y <= VILLAGE_WATER_EDGE || y > VILLAGE_WATER_LAST - 2) {
        return 0;
    }
    return AREA_MAP_GRID_ROW(VILLAGE_WATER_EDGE)[x];
}

SEAM_HELPER static u32 Viewport_VillageMaterial(u32 edge, s32 x, s32 y) {
    /* The seabed occupies two pairs of vertical tiles and a flat deep tile.
     * Retain the current area's palette, page, lights and western draw order. */
    static const u8 slope[VILLAGE_SLOPE_ROWS] = {212, 228, 213, 229};
    const s32       row                       = y - VILLAGE_WATER_EDGE - 1;
    const u32       uv                        = (u32)row < VILLAGE_SLOPE_ROWS ? slope[row] : VILLAGE_DEEP_TILE;
    if (x == VILLAGE_SHORE_LEFT && row >= VILLAGE_SLOPE_ROWS - 1) {
        edge &= ~(1u << 30);
    }
    return (edge & ~(u32)VILLAGE_TILE_MASK) | uv;
}

SEAM_HELPER void Area_CellDrawExtendedRing(s32 depth_threshold) {
    ViewportRingExtents ext;
    const ViewportSea*  sea;
    int                 ocean;
    int                 village;
    int                 fishing;
    int                 battle_edges;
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
    ocean        = Viewport_WideSea();
    village      = Viewport_VillageShore(&ext);
    fishing      = Viewport_FishingPond(&ext);
    battle_edges = g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE && ext.margin > 0;
    sea          = Viewport_OpenWater(ext.margin);
    width        = ext.bundle->width;
    height       = ext.bundle->height;
    origin_x     = g_AreaMap.tile_origin_x;
    origin_y     = g_AreaMap.tile_origin_y;
    bank         = g_GfxBufferIndex;
    screen_xy    = g_ScratchPad.screen;
    ext_count    = 0;
    {
        const s32 cull_left  = HOOK_VIEWPORT_LEFT();
        const s32 cull_right = HOOK_VIEWPORT_RIGHT();

        for (px = -ext.pad_r; px <= VIEWPORT_CELL_LAST_SLICE + ext.pad_r; px++) {
            s32       clamped_row = ClampS32(px, 0, AREA_CELL_GRID_ROWS - 2);
            const int backdrop    = battle_edges && px <= depth_threshold;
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

                s8  ocean_corners[4];
                int open_sea;
                int village_floor;
                int outside;
                int in_ring;

                tile_x  = DecompWs_ExtTileX(origin_x, px, py);
                tile_y  = DecompWs_ExtTileY(origin_y, px, py);
                outside = tile_x <= 0 || tile_x >= width - 1 || tile_y <= 0 || tile_y >= height - 1;
                in_ring = DecompWs_InMainRingCell(px, py, g_AreaMap.grid_row, ext.active_inset);
                if (in_ring && !sea && !village && !(outside && (ocean || fishing))) {
                    continue;
                }

                tile = outside ? 0 : AREA_MAP_GRID_ROW(tile_y)[tile_x];
                if (in_ring && tile != 0) {
                    continue;
                }
                open_sea      = 0;
                village_floor = 0;
                if (village && !outside && !tile) {
                    tile          = Viewport_VillageFloor(tile_x, tile_y);
                    village_floor = tile != 0;
                    if (village_floor) {
                        memcpy(ocean_corners, AREA_MAP_CELLS[tile_y * width + tile_x].corner_height,
                               sizeof(ocean_corners));
                        open_sea = 1;
                    }
                } else if (ocean) {
                    const s32 row = outside ? Viewport_RepeatCoord(tile_y, 1) : tile_y;
                    if (outside && tile_x <= ZIG_SEA_LAST) {
                        tile = AREA_MAP_GRID_ROW(row)[Viewport_RepeatCoord(tile_x, 1)];
                    }
                    if (Viewport_OceanTile(tile)) {
                        const s32 left   = ClampS32(tile_x, 1, ZIG_SEA_LAST);
                        const s8* wave   = s_ZigSurface[row * ZIG_MAP_W + left].corner_height;
                        ocean_corners[0] = ocean_corners[2] = wave[0];
                        ocean_corners[1] = ocean_corners[3] = wave[tile_x <= 0 ? 0 : 1];
                        open_sea                            = 1;
                    }
                } else if (outside && fishing) {
                    tile     = Viewport_FishingTile(tile_x, tile_y, ocean_corners);
                    open_sea = tile != 0;
                } else if (sea && (tile == 0 || (sea->area == AREA_ID_KOMBINAT && tile == KOMBINAT_SEA_CAP))) {
                    const u16 water_tile = Viewport_SeaTile(sea, tile_x, tile_y);
                    if (water_tile != 0) {
                        tile = water_tile;
                        memset(ocean_corners, sea->level, sizeof(ocean_corners));
                        open_sea = 1;
                    }
                }
                if (tile == 0 || (outside && !open_sea)) {
                    if (!in_ring) {
                        g_AreaBackdropFlags |= 1;
                    }
                    continue;
                }
                if (ext_count + 3 > VIEWPORT_EXT_CELL_CAPACITY) {
                    return;
                }
                heights = open_sea ? ocean_corners : AREA_MAP_CELLS[tile_y * width + tile_x].corner_height;
                g_ScratchPadVectors[0].vx = tile_x * 128 - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                g_ScratchPadVectors[0].vy = tile_y * 128 - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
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
                if (village_floor) {
                    tile_word = Viewport_VillageMaterial(tile_word, tile_x, tile_y);
                } else if (fishing && tile_y > FISH_LAST_ROW) {
                    tile_word ^= FISH_FLIP_V;
                }
                flags = ((tile_word & 0x40000000) >> 15) | (tile_word & 0x4000);
                Area_ApplyTileToQuad(tile_word, top_prim, 1);

                next_row_heights = open_sea ? heights : heights + width * 4;
                south_word       = 0;
                has_south = !open_sea && ((next_row_heights[0] < heights[2]) | (next_row_heights[1] < heights[3]));
                if (has_south) {
                    south_word = *entry++;
                    flags |= (south_word & 0x40000000) >> 18;
                }
                east_word = 0;
                has_east  = !open_sea && ((heights[4] < heights[1]) | (heights[6] < heights[3]));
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
                    s32 wall_y = (tile_y - 0x80) * 128;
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
                        Viewport_LinkPacket(
                            clamped_row,
                            DecompWs_WallList(bank, flags, 12,
                                              backdrop && DecompWs_SteppedEdge(AREA_MAP_TILES, AREA_MAP_GRID, width,
                                                                               height, tile_x, tile_y, 0),
                                              eh),
                            wall_prim);
                        gte_stsxy3((s32*)&wall_prim->x3, (s32*)&wall_prim->x2, (s32*)screen_xy);
                    } else {
                        ext_count--;
                    }
                }

                if (has_south) {
                    s32 south_y = (tile_y << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
                    s32 wall_x  = (tile_x - 0x80) * 128;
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
                        Viewport_LinkPacket(
                            clamped_row,
                            DecompWs_WallList(bank, flags, 11,
                                              backdrop && DecompWs_SteppedEdge(AREA_MAP_TILES, AREA_MAP_GRID, width,
                                                                               height, tile_x, tile_y, 1),
                                              sh),
                            wall_prim);
                        gte_stsxy3((s32*)&wall_prim->x2, (s32*)&wall_prim->x3, (s32*)screen_xy);
                    } else {
                        ext_count--;
                    }
                }
            }
        }
    }
}

SEAM_HELPER static void Area_DrawCellRecordCommands(const ViewportRecord* placement) {
    u8* record     = AREA_MAP_BYTES + placement->offset;
    s32 cell_words = ((AreaMapCellHeader*)record)->words_02;
    s32 cell_x     = placement->column;
    s32 cell_y     = placement->row;
    u8* end        = record + cell_words * 4;
    u8* cmd        = record + 4;

    while (end - cmd >= 4) {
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
            /* A repeated wave has no separate guest model identity. */
            HOOK_BEGIN_FIELD_MODEL(cell_x == record[1] && cell_y == record[0] ? cmd : NULL);
            draw((draw == Area_DrawCellPlume) ? NULL : cmd, cell_x, cell_y);
            HOOK_END_FIELD_DRAW();
        }
        cmd += step_bytes;
    }
}

/* A repeated water record must have a matching neighbour with identical
 * geometry, material and visibility condition. */
SEAM_HELPER static int Viewport_WavePair(const u8* previous, const u8* record, s32 x, s32 y) {
    enum {
        WAVE_COMMAND_WORDS = 6,
        WAVE_BYTES         = 28
    };

    return previous != NULL && record - previous == WAVE_BYTES && previous[0] == y && previous[1] == x - 2 &&
           record[6] == WAVE_COMMAND_WORDS && record[7] == 0 && memcmp(previous + 4, record + 4, WAVE_BYTES - 4) == 0;
}

SEAM_HELPER static void Viewport_PlaceRecord(const ViewportRingExtents* ext, const u8* record, s32 x, s32 y) {
    const s32 dx      = x - g_AreaMap.tile_origin_x;
    const s32 dy      = y - g_AreaMap.tile_origin_y;
    const s32 raw_row = dx + dy;
    const s32 col     = DecompWs_FloorDiv2(dx - dy);

    if (raw_row >= -ext->pad_r && raw_row <= VIEWPORT_CELL_LAST_SLICE + ext->pad_r && col >= -ext->pad_c &&
        col <= VIEWPORT_CELL_MAX_COL + ext->pad_c &&
        (x != record[1] || y != record[0] ||
         !DecompWs_InMainRingCell(raw_row, col, g_AreaMap.grid_row, ext->active_inset))) {
        const s32 slice = ClampS32(raw_row, 0, VIEWPORT_CELL_MAX_DRAW_ROW);
        const u16 n     = s_AreaWsExtRecordCounts[slice];
        if (n < VIEWPORT_EXT_SLICE_CAPACITY) {
            s_AreaWsExtRecords[slice][n].offset = (u32)(record - AREA_MAP_BYTES);
            s_AreaWsExtRecords[slice][n].column = (s16)x;
            s_AreaWsExtRecords[slice][n].row    = (s16)y;
            s_AreaWsExtRecordCounts[slice]      = (u16)(n + 1u);
        }
    }
}

/* The first pair at columns 2 and 4 owns the west edge and northwest corner.
 * The final half-depth row borders the shore and only repeats westward. */
SEAM_HELPER static void Viewport_FishingWater(const ViewportRingExtents* ext, const u8* record, s32 x, s32 y) {
    s32 col;
    s32 row;
    if (y < 2 || y > FISH_WATER_END || (y != FISH_WATER_END && (y & 1)) || x < 4 || x > FISH_LAST_COL || (x & 1)) {
        return;
    }
    if (x == 4) {
        for (col = FISH_WEST; col < 2; col += 2) {
            Viewport_PlaceRecord(ext, record, col, y);
        }
    }
    if (y == 2) {
        for (col = x == 4 ? FISH_WEST : x; col <= x; col += 2) {
            for (row = FISH_NORTH; row < 2; row += 2) {
                Viewport_PlaceRecord(ext, record, col, row);
            }
        }
    }
}

SEAM_HELPER static void Viewport_VillageWater(const ViewportRingExtents* ext, const u8* record, s32 x) {
    const s32 first_pair = VILLAGE_SHORE_LEFT + 3;
    s32       col;
    s32       row;
    if (x < first_pair || x >= VILLAGE_SHORE_RIGHT || !(x & 1)) {
        return;
    }
    for (col = x == first_pair ? x - 2 : x; col <= x; col += 2) {
        for (row = VILLAGE_WATER_EDGE + 2; row <= VILLAGE_WATER_LAST; row += 2) {
            Viewport_PlaceRecord(ext, record, col, row);
        }
    }
}

SEAM_HELPER void Area_PrepareExtendedRecords(void) {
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
    u8*                   previous = NULL;
    s32                   remaining_words;
    int                   village;
    int                   tide;
    int                   fishing;

    if (!Viewport_ComputeRingExtents(&ext)) {
        if (s_cache_valid) {
            for (i = 0; i < AREA_CELL_GRID_ROWS; i++) {
                s_AreaWsExtRecordCounts[i] = 0;
            }
            s_cache_valid = 0;
        }
        return;
    }
    fishing = Viewport_FishingPond(&ext);
    /* A flat pond spans rows 6 to 31 throughout the survey. Only its width
     * expands. Folding distant water into slice zero crowds out the rim. */
    if (fishing && !ext.rotated && g_AreaCameraOffsetX == 0 && g_AreaCameraOffsetY == 0 && g_AreaCameraOffsetZ == 0) {
        ext.pad_r = 0;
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
    village           = Viewport_VillageShore(&ext);
    tide   = ext.margin > 0 && g_GameArea.area_id == AREA_ID_TIDAL_CAVES_OUTSIDE && Viewport_OpenWater(ext.margin);
    record = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4;
    /* Commands occupy whole words before the optional height table. A
     * malformed length cannot supply a donor beyond that section. */
    remaining_words = (s32)ext.bundle->height_offset - g_AreaMapBundle.cell_record_offset;
    while (remaining_words > 0 && Seam_ReadLE32(record) != 0) {
        const s32 cell_words = ((AreaMapCellHeader*)record)->words_02;
        const s32 cell_x     = ((AreaMapCellHeader*)record)->x_01;
        const s32 cell_y     = ((AreaMapCellHeader*)record)->y_00;

        enum {
            TIDE_EDGE         = 75,
            TIDE_ROWS_END     = 58,
            WAVE_RECORD_WORDS = 7
        };

        if (cell_words <= 0 || cell_words > remaining_words) {
            break;
        }
        Viewport_PlaceRecord(&ext, record, cell_x, cell_y);
        if ((tide || fishing || village) && cell_words == WAVE_RECORD_WORDS &&
            Viewport_WavePair(previous, record, cell_x, cell_y)) {
            if (fishing) {
                Viewport_FishingWater(&ext, record, cell_x, cell_y);
            } else if (village && cell_y == VILLAGE_WATER_EDGE) {
                Viewport_VillageWater(&ext, record, cell_x);
            } else if (tide && cell_x == TIDE_EDGE && cell_y >= 2 && cell_y <= TIDE_ROWS_END && !(cell_y & 1)) {
                s32 x;
                for (x = cell_x + 2; x < ext.bundle->width; x += 2) {
                    Viewport_PlaceRecord(&ext, record, x, cell_y);
                }
            }
        }
        remaining_words -= cell_words;
        previous = record;
        record += cell_words * 4;
    }
}

SEAM_HELPER void Area_DrawExtendedRecordsSlice(s32 scene) {
    u16 i;
    u16 count;

    if (scene < 0 || scene >= AREA_CELL_GRID_ROWS) {
        return;
    }
    count = s_AreaWsExtRecordCounts[scene];
    for (i = 0; i < count; i++) {
        Area_DrawCellRecordCommands(&s_AreaWsExtRecords[scene][i]);
    }
}

SEAM_HELPER void Area_DrawExtendedRecords(void) {
    s32 slice;

    Area_PrepareExtendedRecords();
    for (slice = 0; slice < VIEWPORT_CELL_LAST_SLICE; slice++) {
        Area_DrawExtendedRecordsSlice(slice);
    }
}

#else
typedef int bof3_viewport_cells_empty_tu;
#endif
