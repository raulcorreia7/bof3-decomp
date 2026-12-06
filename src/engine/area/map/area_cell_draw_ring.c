#include "engine/slus/slus.h"

#include <inline_c.h>

#define SCRATCH_AT(type, off)       ((type*)((u8*)&g_ScratchPad + (off)))
#define SCRATCH(type, off)          (*SCRATCH_AT(type, off))

/* Appends the packet to a list of the cell ordering table. */
#define LINK_PACKET(row, list, pkt) (setaddr(g_AreaCellPacketLists[row][list].tail, pkt), g_AreaCellPacketLists[row][list].tail = (P_TAG*)(pkt))

/* Draws the visible window of the 0x37 by 0x1C tile ring. */
/* func_801530D0 */
MATCH s32 Area_CellDrawRing(void) {
    s32       grid_row;
    s32       next_row;
    s32       next_col;
    s32       wrapped;
    s32       tilt;
    s32       ring;
    s32       inner;
    s32       outer;
    s32       depth_threshold;
    u8*       map_width_ptr;
    s8*       rec;
    s32       width;
    s32       v;
    s32       temp;
    s32       col;
    s32       fp;
    s32       s6;
    s32       s2;
    u16       v16;
    u32       word;
    AreaCell* cell;
    POLY_FT4* prim;
    POLY_FT4* pkt;
    POLY_FT4* pkt2;
    POLY_FT4* link;
    u16       ux;
    u16       uy;
    s32       ring_cell;
    s8*       below;
    u8*       low_min;
    s8*       heights;
    s8*       side;
    s8*       back;
    s16*      sxy;
    SVECTOR*  quad;

    /* FAKE: retail has a third unused 8-byte slot with no source found; this constructor leaves it (frame 112 without). */
    Coord pad = {0};

    Area_CellResetPacketLists();
    tilt                  = g_AreaCameraAngle.vz - 0x200;
    tilt                  = ABS(tilt);
    v                     = g_AreaTileOriginX;
    wrapped               = g_AreaTileOriginY;
    g_AreaCellPacketCount = 0;
    D_8014933A &= 0xFE;
    ring              = (0x160 - tilt) / 50;
    SCRATCH(s32, 0xC) = ring;
    depth_threshold   = (g_AreaTargetCellX - v) + (g_AreaTargetCellY - wrapped) + 8;
    width             = 0;
    if (width < ring) {
        width = ring - 1;
    }
    SCRATCH(s32, 0xC) = width;
    ring_cell         = (s16)g_AreaCameraOffsetZ / 650;
    inner             = 0;
    if (width >= (s16)ring_cell) {
        inner = width - (s16)ring_cell;
    }
    SCRATCH(s32, 0xC) = inner;
    if (g_GameRequestFlags & AREA_LOAD_FLAG_WORLD_MAP) {
        outer = 0;
        if (inner >= 2) {
            outer = inner - 2;
        }
        SCRATCH(s32, 0xC) = outer;
    }
    s6 = 0;
    if (g_AreaSceneMode == 0x23) {
        SCRATCH(s32, 0xC) = 0;
    }
    map_width_ptr = MEM_PTR(u8, MAP_BUNDLE_BASE);
    grid_row      = g_AreaGridRowCursor;
    D_80149341    = SCRATCH(s32, 0xC);
    low_min       = SCRATCH_AT(u8, 0);
    do {
        next_row = 0;
        if (grid_row != 0x37) {
            next_row = grid_row + 1;
        }
        grid_row = next_row;
        col      = g_AreaGridColCursor + SCRATCH(s32, 0xC);
        wrapped  = col;
        if (col >= AREA_CELL_GRID_COLS) {
            wrapped = col - AREA_CELL_GRID_COLS;
        }
        col = wrapped;
        for (fp = 0; fp < (0x1C - (SCRATCH(s32, 0xC) * 2)); fp++) {
            sxy      = D_1F800034;
            quad     = SCRATCH_AT(SVECTOR, 0x1C);
            next_col = 0;
            if (col != 27) {
                next_col = col + 1;
            }
            col  = next_col;
            cell = &g_AreaCells[grid_row][col];
            if ((cell->tile_x == 0) || (cell->tile_y == 0)) {
                Area_CellReleasePrims(cell);
                D_8014933A |= 1;
            } else {
                g_ScratchPadVectors[0].vx = (cell->tile_x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                g_ScratchPadVectors[0].vy = (cell->tile_y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
                {
                    /* FAKE: retail keeps the row address in v0 and the column offset in v1; pure C swaps them (7 rows). */
                    FAKE_REG(s8*, row, "v0");

                    row        = (s8*)(cell->tile_y * *map_width_ptr * 4 + (MAP_BUNDLE_BASE + 0x30));
                    D_1F800010 = (s8*)(cell->tile_x * 4 + (s32)row);
                }
                g_ScratchPadVectors[0].vz = -(D_1F800010[0] * 0x10);
                gte_ldv0(&g_ScratchPadVectors[0]);
                gte_rtps();
                gte_stsxy(sxy);
                if (((u16)(sxy[0] + 0x32) >= 0x1A5U) || ((u16)(sxy[1] + 0xC8) >= 0x1EBU)) {
                    Area_CellReleasePrims(cell);
                } else {
                    s2 = cell->prim_slot & AREA_CELL_PRIM_MASK;
                    if (s2 != 0) {
                        prim = g_AreaCellPrims[s2];
                        v16  = prim[0].pad1;
                        if (v16 != 0) {
                            Area_CellUpload(cell->tile_x, cell->tile_y, prim, v16 - 1);
                            prim[0].pad1 = 0;
                        }
                        goto block_38;
                    }
                    cell->prim_slot = Area_CellAllocPrimSlot();
                    s2              = cell->prim_slot;
                    if (s2 != 0) {
                        side = D_1F800010;
                        prim = g_AreaCellPrims[s2];
                        if (((side[4] < ((*(s32*)side << 0x10) >> 0x18)) | (side[6] < (*(s32*)side >> 0x18))) != 0) {
                            prim[1].pad1 = Area_CellAllocPrimSlot();
                        }
                        back  = D_1F800010;
                        below = (s8*)(*map_width_ptr * 4 + (s32)back);
                        if (((below[0] < ((*(s32*)back << 8) >> 0x18)) | (((*(s32*)below << 0x10) >> 0x18) < (*(s32*)back >> 0x18))) != 0) {
                            prim[1].pad2 = Area_CellAllocPrimSlot();
                        }
                        cell->prim_slot |= Area_CellUpload(cell->tile_x, cell->tile_y, prim, g_GfxBufferIndex);
                        v = 1;
                        if (g_GfxBufferIndex == 0) {
                            v = 2;
                        }
                        prim[0].pad1 = v;
                    block_38:
                        pkt               = (POLY_FT4*)(g_GfxBufferIndex * sizeof(POLY_FT4) + (u32)prim);
                        *(u32*)&pkt->x0   = *(u32*)sxy;
                        ux                = SP_REF(s16, 0x14);
                        uy                = SP_REF(s16, 0x16);
                        heights           = D_1F800010;
                        SP_REF(s16, 0x1C) = ux + 0x80;
                        SP_REF(s16, 0x1E) = uy;
                        SP_REF(s16, 0x20) = -(((*(s32*)heights << 0x10) >> 0x18) * 0x10);
                        SP_REF(s16, 0x24) = ux;
                        SP_REF(s16, 0x26) = uy + 0x80;
                        SP_REF(s16, 0x28) = -(heights[2] * 0x10);
                        SP_REF(s16, 0x2C) = ux + 0x80;
                        SP_REF(s16, 0x2E) = uy + 0x80;
                        SP_REF(s16, 0x30) = -(heights[3] * 0x10);
                        gte_ldv3c(quad);
                        pkt2 = &g_AreaCellPrims[s2][g_GfxBufferIndex];
                        gte_rtpt();
                        if (cell->prim_slot & 0x8000) {
                            if (cell->prim_slot & 0x4000) {
                                LINK_PACKET((s6 != 0) ? s6 - 1 : 0, g_GfxBufferIndex, pkt);
                            } else {
                                LINK_PACKET(s6, g_GfxBufferIndex + 2, pkt);
                            }
                        } else if ((cell->prim_slot & 0x4000) && ((g_AreaDrawMode == GFX_LAYER_FIELD_SCENE) || ((g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) && (depth_threshold < s6)))) {
                            {
                                /* FAKE: retail keeps the first height byte in v0 and the reload in v1; pure C swaps them (10 rows). */
                                FAKE_REG(u32, first, "v0");

                                first    = *(u32*)heights ^ 0x80;
                                *low_min = first;
                                word     = *(u32*)heights >> 8;
                                if (((word & BYTE_MASK) ^ 0x80) < (first & BYTE_MASK)) {
                                    *low_min = word ^ 0x80;
                                }
                            }
                            rec = D_1F800010;
                            v16 = *(u16*)(rec + 2);
                            if (((v16 & BYTE_MASK) ^ 0x80) < *low_min) {
                                *low_min = v16 ^ 0x80;
                            }
                            v16 = (u8)rec[3];
                            if (((v16 & BYTE_MASK) ^ 0x80) < *low_min) {
                                *low_min = v16 ^ 0x80;
                            }
                            temp = g_AreaCellPacketCount;
                            g_AreaCellPacketCount += 1;
                            g_AreaCellPackets[temp] = (s6 << 0x18) | (cell->prim_slot & AREA_CELL_PRIM_MASK) | (*low_min << 0x10);
                        } else {
                            LINK_PACKET(s6, g_GfxBufferIndex, &prim[g_GfxBufferIndex]);
                        }
                        gte_stsxy3((s32*)&prim[g_GfxBufferIndex].x1, (s32*)&prim[g_GfxBufferIndex].x2, (s32*)&prim[g_GfxBufferIndex].x3);
                        v16 = g_AreaCellPrims[s2][1].pad1;
                        if (v16 != 0) {
                            s32 edge;
                            s32 span;
                            s32 buffer;

                            buffer           = g_GfxBufferIndex;
                            link             = &g_AreaCellPrims[v16][buffer];
                            *(u32*)&link->x0 = *(u32*)&pkt2->x3;
                            *(u32*)&link->x1 = *(u32*)&pkt2->x1;
                            edge             = cell->tile_x;
                            edge <<= 7;
                            edge -= AREA_CELL_ORIGIN - AREA_CELL_HALF;
                            g_ScratchPadVectors[0].vx = edge;
                            span                      = cell->tile_y;
                            span -= 0x80;
                            span <<= 7;
                            g_ScratchPadVectors[0].vy = span - AREA_CELL_HALF;
                            {
                                s8* row;

                                row        = (s8*)(cell->tile_y * g_AreaMapBundle.width * 4 + (MAP_BUNDLE_BASE + 0x34));
                                D_1F800010 = (s8*)(cell->tile_x * 4 + (s32)row);
                            }
                            g_ScratchPadVectors[0].vz = -(D_1F800010[0] * 0x10);
                            span += AREA_CELL_HALF;
                            g_ScratchPadVectors[1].vx = edge;
                            g_ScratchPadVectors[1].vy = span;
                            g_ScratchPadVectors[1].vz = -((s8) * (u16*)(D_1F800010 + 2) * 0x10);
                            gte_ldv3c(&g_ScratchPadVectors[0]);
                            setaddr(g_AreaCellPacketLists[s6][buffer + (((cell->prim_slot >> 0xC) & 2) ^ 2)].tail, link);
                            gte_rtpt();
                            g_AreaCellPacketLists[s6][buffer + (((cell->prim_slot >> 0xC) & 2) ^ 2)].tail = (P_TAG*)link;
                            gte_stsxy3((s32*)&link->x3, (s32*)&link->x2, (s32*)sxy);
                        }
                        v16 = g_AreaCellPrims[s2][1].pad2;
                        if (v16 != 0) {
                            s32 edge;
                            s32 span;
                            s32 buffer;

                            buffer           = g_GfxBufferIndex;
                            link             = &g_AreaCellPrims[v16][buffer];
                            *(u32*)&link->x0 = *(u32*)&pkt2->x2;
                            *(u32*)&link->x1 = *(u32*)&pkt2->x3;
                            span             = cell->tile_x;
                            span -= 0x80;
                            span <<= 7;
                            g_ScratchPadVectors[0].vx = span - AREA_CELL_HALF;
                            edge                      = cell->tile_y;
                            edge <<= 7;
                            edge -= AREA_CELL_ORIGIN - AREA_CELL_HALF;
                            g_ScratchPadVectors[0].vy = edge;
                            {
                                s8* row;

                                row        = (s8*)((cell->tile_y + 1) * g_AreaMapBundle.width * 4 + (MAP_BUNDLE_BASE + 0x30));
                                D_1F800010 = (s8*)(cell->tile_x * 4 + (s32)row);
                            }
                            g_ScratchPadVectors[0].vz = -(D_1F800010[0] * 0x10);
                            span += AREA_CELL_HALF;
                            g_ScratchPadVectors[1].vx = span;
                            SP_REF(s16, 0x1E)         = edge;
                            SP_REF(s16, 0x20)         = -(((*(s32*)D_1F800010 << 0x10) >> 0x18) * 0x10);
                            gte_ldv3c(&g_ScratchPadVectors[0]);
                            setaddr(g_AreaCellPacketLists[s6][buffer + (((cell->prim_slot >> 0xB) & 2) ^ 2)].tail, link);
                            gte_rtpt();
                            g_AreaCellPacketLists[s6][buffer + (((cell->prim_slot >> 0xB) & 2) ^ 2)].tail = (P_TAG*)link;
                            gte_stsxy3((s32*)&link->x2, (s32*)&link->x3, (s32*)sxy);
                        }
                    }
                }
            }
        }
        s6 += 1;
    } while (s6 < 0x37);
    Area_CellSortPackets();
}
