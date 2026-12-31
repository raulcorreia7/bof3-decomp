#include "engine/slus/slus.h"
#include "hooks/mods.h"
#include "platform/platform.h"
#include "hooks/runtime.h"
#include "hooks/viewport.h"

/* The area cell palette, tile to quad, quad find, add and tint. */

/* Maps a map cell (x, y) through the rotated isometric cell grid into (row, col), returning early if out of bounds. */
#define AREA_CELL_GRID_COORDS(x, y, x_origin, dx, dy, row, col, next, one, ret_stmt) \
    (dx)  = (x) - (x_origin);                                                        \
    (dy)  = (y) - g_AreaMap.tile_origin_y;                                           \
    (row) = (dx) + (dy);                                                             \
    if ((u32)(row) >= AREA_CELL_GRID_ROWS) {                                         \
        ret_stmt;                                                                    \
    }                                                                                \
    (next) = (row) + 1;                                                              \
    (row)  = g_AreaMap.grid_row + (next);                                            \
    (row)  = ((row) >= AREA_CELL_GRID_ROWS) ? ((row) - AREA_CELL_GRID_ROWS) : (row); \
    (col)  = (dx) - (dy);                                                            \
    (one)  = 1;                                                                      \
    if ((u32)(col) >= AREA_CELL_GRID_ROWS) {                                         \
        ret_stmt;                                                                    \
    }                                                                                \
    (col) = g_AreaMap.grid_column + ((col) / 2 + (one));                             \
    (col) = ((col) >= AREA_CELL_GRID_COLS) ? ((col) - AREA_CELL_GRID_COLS) : (col)

/* Walks a map cell's quad commands, switching 0x23 commands to 0x24 and toggling bit 0 on matching palette objects. */
#define AREA_CELL_TOGGLE_PALETTE(x, y, expected_val, new_val_expr)                                                 \
    dx      = (x) - g_AreaMap.tile_origin_x;                                                                       \
    dy      = (y) - g_AreaMap.tile_origin_y;                                                                       \
    changed = 0;                                                                                                   \
    row     = dx + dy;                                                                                             \
    if ((u32)row >= AREA_CELL_GRID_ROWS) {                                                                         \
        return 0;                                                                                                  \
    }                                                                                                              \
    next = row + 1;                                                                                                \
    row  = g_AreaMap.grid_row + next;                                                                              \
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : row;                                       \
    col  = dx - dy;                                                                                                \
    one  = 1;                                                                                                      \
    if ((u32)col >= AREA_CELL_GRID_ROWS) {                                                                         \
        return 0;                                                                                                  \
    }                                                                                                              \
    col  = g_AreaMap.grid_column + (col / 2 + one);                                                                \
    col  = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : col;                                       \
    cell = g_AreaCellGrid[row][col];                                                                               \
    if (cell == 0) {                                                                                               \
        return 0;                                                                                                  \
    }                                                                                                              \
    map   = AREA_MAP_BYTES;                                                                                        \
    entry = (u8*)(g_AreaMapBundle.cell_record_offset * 4 + (uptr)(map + cell * 4));                                \
    end   = entry + (*(u16*)(entry - 2) * 4 - 4);                                                                  \
    if (entry != end) {                                                                                            \
        do {                                                                                                       \
            word = *(s32*)entry;                                                                                   \
            if ((word & 0xFF000000) == 0x23000000) {                                                               \
                command      = (word & 0xFFFFFF) | 0x24000000;                                                     \
                *(s32*)entry = command;                                                                            \
                object =                                                                                           \
                    (s32*)((*MEM_PTR(u16, MAP_BUNDLE_BASE + DECOMP_OFFSETOF(AreaMapBundle, object_list_28)) * 4) + \
                           AREA_MAP_BYTES + (command & HALF_MASK) * 4);                                            \
                value = *object;                                                                                   \
                if ((value & 0xF001) == (expected_val)) {                                                          \
                    *object = (new_val_expr);                                                                      \
                    changed = 1;                                                                                   \
                }                                                                                                  \
            }                                                                                                      \
            entry += entry[2] * 4;                                                                                 \
        } while (entry != end);                                                                                    \
    }                                                                                                              \
    return changed

/* Probes the bundle cell grid. */
/* func_8015507C */
MATCH s32 Area_CellSetPalette(s32 x, s32 y) {
    s16  dx;
    s16  dy;
    s32  row;
    s32  col;
    s32  one;
    s32  next;
    u16  cell;
    u8*  map;
    u8*  entry;
    u8*  end;
    s32  word;
    s32  command;
    s32  value;
    s32  changed;
    s32* object;

    AREA_CELL_TOGGLE_PALETTE(x, y, 0x8000, value | 0x1);
}

/* Probes the bundle cell grid. */
/* func_80155218 */
MATCH u8 Area_CellClearPalette(s32 x, s32 y) {
    u8*  map;
    u8*  entry;
    u8*  end;
    s16  dx;
    s16  dy;
    s32  row;
    s32  col;
    s32  next;
    s32  one;
    s32  word;
    s32  command;
    s32  value;
    s32  changed;
    s32* object;
    u16  cell;

    AREA_CELL_TOGGLE_PALETTE(x, y, 0x8001, value & (~1));
}

/* Clears the cell byte in the map's byte-code table, maps the cell through the grid table g_AreaCellGrid, then walks the cell's primitive list and rewrites the render code of every quad command to 0x30. */
/* func_801553B8 */
MATCH void Area_CellClear(s32 x, s32 y) {
    AreaMapBundle* map;
    u8*            prim;
    u8*            end;
    s16            dx;
    s16            dy;
    s32            row;
    s32            col;
    s32            next;
    s32            one;
    u16            cell;

    map                                             = AREA_MAP_BUNDLE;
    (g_AreaCellCodes + (s16)y * map->width)[(s16)x] = 0;
    dx                                              = (x - ((u16)g_AreaMap.tile_origin_x - 1));
    dy                                              = (y - g_AreaMap.tile_origin_y);
    row                                             = dx + dy;
    if ((u32)row >= AREA_CELL_GRID_ROWS)
        return;
    next = row + 1;
    row  = g_AreaMap.grid_row + next;
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : row;
    col  = dx - dy;
    if ((u32)col >= AREA_CELL_GRID_ROWS)
        return;
    one  = 1;
    col  = g_AreaMap.grid_column + (col / 2 + one);
    col  = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : col;
    cell = g_AreaCellGrid[row][col];
    if (cell != 0) {
        prim = (u8*)(g_AreaMapBundle.cell_record_offset * 4 + (sptr)((u8*)map + cell * 4));
        end  = prim + (*(u16*)(prim - 2) * 4 - 4);
        while (prim != end) {
            if ((*(u32*)prim & 0xFF000000) == 0x03000000 || (*(u32*)prim & 0xFF000000) == 0x09000000 ||
                (*(u32*)prim & 0xFF000000) == 0x27000000) {
                *(u32*)prim = (*(u32*)prim & 0xFFFFFF) | 0x30000000;
            }
            prim += *(u8*)(prim + 2) * 4;
        }
    }
}

/* Retail keeps four of them eight bytes apart at sp+0x18, one cell above the array it declares. */
typedef union AreaTileCorner {
    s32 word;

    struct {
        u16 u;
        u16 v;
    } at;

    RECT rect;
} AreaTileCorner;

/* Each tile table entry is one word: u in its signed top byte, then v, then the width and height (table A) or the far corner (table B). */

/* func_80155560 */
MATCH void Area_ApplyTileToQuad(u32 part_word, POLY_FT4* prim, s32 mode) {
    AreaTileCorner uv[AREA_TILE_CORNER_SLOTS];
    s32*           rect;
    AreaMapBundle* bundle;
    POLY_FT4*      poly;
    s32            flag;
    s32            sel;
    s32            pal;
    s32            clut;
    s32            tpage;
    s32            swap;
    s32            i;
    s32            u;
    s32            v;
    s32            lum;

    flag = !((s32)part_word >> 31);
    sel  = ((s32)part_word >> 28) & 3;
    if (part_word & 0xF00) {
        if (part_word & 0x800) {
            bundle     = AREA_MAP_BUNDLE;
            rect       = (s32*)(bundle->tile_offsets[sel].quad_uvs * 4 + ((part_word & 0x7FF) * 8 + (uptr)bundle));
            uv[1].at.u = *rect >> 24;
            uv[1].at.v = (*rect >> 16) & BYTE_MASK;
            uv[2].at.u = (*rect >> 8) & BYTE_MASK;
            uv[2].at.v = *rect & BYTE_MASK;
            rect++;
            uv[3].at.u = *rect >> 24;
            uv[3].at.v = (*rect >> 16) & BYTE_MASK;
            uv[4].at.u = (*rect >> 8) & BYTE_MASK;
            uv[4].at.v = *rect & BYTE_MASK;
        } else {
            bundle     = AREA_MAP_BUNDLE;
            rect       = (s32*)(bundle->tile_offsets[sel].rect_uvs * 4 + ((part_word & BYTE_MASK) * 4 + (uptr)bundle));
            uv[1].at.u = uv[3].at.u = ((AreaTileRect*)rect)->raw >> 24;
            uv[1].at.v = uv[2].at.v = (((AreaTileRect*)rect)->raw >> 16) & BYTE_MASK;
            uv[2].at.u = uv[4].at.u = uv[1].at.u + ((((AreaTileRect*)rect)->raw >> 8) & BYTE_MASK);
            uv[3].at.v = uv[4].at.v = uv[1].at.v + (((AreaTileRect*)rect)->raw & BYTE_MASK);
        }
    } else {
        u          = (part_word & 0xF) << 4;
        v          = part_word & 0xF0;
        uv[1].at.u = uv[3].at.u = u;
        uv[1].at.v = uv[2].at.v = v;
        uv[2].at.u = uv[4].at.u = u | 0xF;
        uv[3].at.v = uv[4].at.v = v | 0xF;
    }
    if (part_word & 0x40000) {
        swap       = uv[1].word;
        uv[1].word = uv[3].word;
        uv[3].word = uv[4].word;
        uv[4].word = uv[2].word;
        uv[2].word = swap;
    }
    if (part_word & 0x10000) {
        swap       = uv[1].word;
        uv[1].word = uv[2].word;
        uv[2].word = swap;
        swap       = uv[3].word;
        uv[3].word = uv[4].word;
        uv[4].word = swap;
    }
    if (part_word & 0x20000) {
        swap       = uv[1].word;
        uv[1].word = uv[3].word;
        uv[3].word = swap;
        swap       = uv[2].word;
        uv[2].word = uv[4].word;
        uv[4].word = swap;
    }
    pal  = ((s32)part_word >> 24) & 0xF;
    clut = (pal * flag + 0x1E3) << 6;
    lum  = ((s32)part_word >> 16) & 0xF8;
    if (!flag) {
        clut |= pal;
    }
    tpage = getTPage(flag, (s32)part_word >> 12, (sel << 7) + AREA_TPAGE_X, AREA_TPAGE_Y);
    for (i = 0; i < mode; i++) {
        poly = &prim[i];
        SetSemiTrans(poly, ((s32)part_word >> 15) & 1);
        poly->r0 = poly->g0 = poly->b0 = lum;
        poly->clut                     = clut;
        poly->tpage                    = tpage;
        setUV4(poly, uv[1].at.u, uv[1].at.v, uv[2].at.u, uv[2].at.v, uv[3].at.u, uv[3].at.v, uv[4].at.u, uv[4].at.v);
    }
}

/* Probes the bundle cell grid. */

/* func_801558F0 */
MATCH s32 Area_CellGetId(s32 x, s32 y) {
    s32 dx;
    s32 dy;
    s32 row;
    s32 col;
    s32 one; /* FAKE: the addend must live in its own local; inlining the 1 measures 97.87. */
    s32 next;

    AREA_CELL_GRID_COORDS(x, y, g_AreaMap.tile_origin_x, dx, dy, row, col, next, one, return 0);
    return g_AreaCells[row][col].prim_slot & AREA_CELL_PRIM_MASK;
}

/* Maps the screen cell (column, row) through the cell lookup and returns the pool record for the current display buffer (g_GfxBufferIndex). */
/* func_801559AC */
MATCH POLY_FT4* Area_CellFindQuad(s32 column, s32 row) {
    POLY_FT4* prim;
    s32       index;

    index = Area_CellGetId(column, row);
    if (index == 0) {
        prim = 0;
    } else {
        prim = &g_AreaCellPrims[index][g_GfxBufferIndex];
    }
    return prim;
}

/* Claims a packet slot for the map cell at the packed (x, y) position: an in-range slot under the buffer's packet limit takes a 0x30-byte record whose tag address becomes the cursor. */
/* func_80155A08 */
MATCH void Area_CellAddPrim(s32 x, s32 y, s32 depth, s32 size) {
    u8* cursor;
    u8* next;
    u8* packet;
    u8* limit;
    s32 index;
    s32 value;
    s32 cell;
    s32 seed;
    s32 count;
    s32 addend;

    index = FIX_INT(x) - g_AreaMap.tile_origin_x;
    value = FIX_INT(y) - g_AreaMap.tile_origin_y;
    if (x & HALF_MASK) {
        value += 1;
    }
    /* FAKE: keeps index in its own pseudo so the sum lands in a fresh register; pure C best 93.33. */
    FAKE(index++; index--);
    cell = index;
    cell += value;
    seed = (s8)depth;
    if (y & HALF_MASK) {
        addend = seed + 1;
        count  = cell + addend;
    } else {
        count = cell + seed;
    }
    if (VIEWPORT_CELL_ROW_IN_RANGE(count)) {
        cursor = g_GfxPrimCursor;
        limit  = GFX_PRIM_BUFFER_LIMIT(g_GfxBufferIndex);
        next   = cursor + (size & BYTE_MASK);
        if (next < limit) {
            packet = (u8*)g_AreaCellPacketLists[count][g_GfxBufferIndex + 4].tail;
            setaddr(packet, cursor);
            g_GfxPrimCursor                                         = next;
            g_AreaCellPacketLists[count][g_GfxBufferIndex + 4].tail = (P_TAG*)cursor;
        }
    }
}

/* Unless bit 0 of g_ScenarioState.flags_01 is set, re-tints the palette working copy via Area_PaletteApplyTint (row seeds 0xFFFF and 0xFFF, the cue in delta as the red/green/blue delta) and walks the palette record list g_AreaMapBundle.record_list_offset through Area_PaletteCycle, which marks the palette dirty. */
/* func_80155AF8 */
MATCH void Area_PaletteUpdateTint(s32 delta) {
    if ((g_ScenarioState.flags_01 & 0x1) == 0) {
        Area_PaletteApplyTint(0xFFFF, 0xFFF, delta, delta, delta);
        Area_PaletteCycle();
    }
}

/* Rotates the row/column cursors, walks a segment of the g_AreaCellGrid cell table and dispatches every populated cell's record list through the g_AreaCellDrawHandlers callbacks. */
/* func_80155B40 */
MATCH void Area_CellDrawLayer(s32 layer) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    u32*   packet;
    P_TAG* entry;
    s32    col;
    /* FAKE: Retail keeps the column offset in s6 across the callback calls. */
    FAKE_REG(s32, col_offset, "s6");
    u16* row_base;
    u8*  base;
    u8*  record;
    u8*  end;
    s32  next;
    s32  row;
    s32  index;
    s32  cell;
    s32  cell_x;
    s32  cell_y;
    u32  header;

    entry = g_AreaCellPacketLists[layer][g_GfxBufferIndex].head;
    if (entry != NULL) {
        packet = (u32*)g_GfxFieldSceneOTHead;
        setaddr(packet, entry);
        g_GfxFieldSceneOTHead = (uptr)g_AreaCellPacketLists[layer][g_GfxBufferIndex].tail;
    }

    next = layer + 1;
    row  = g_AreaMap.grid_row + next;
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : row;

    col_offset = VIEWPORT_RING_INSET(g_AreaRingInset);
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        col_offset = (col_offset < 2) ? 0 : col_offset - 2;
    }

    col = row ^ 0x1;
    col &= 1;
    col += g_AreaMap.grid_column + col_offset;
    col = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : col;

    index = 0;
    if ((AREA_CELL_GRID_COLS - col_offset * 2) > 0) {
        base     = (u8*)&g_AreaCellGrid;
        row_base = (u16*)(base + row * AREA_CELL_GRID_COLS * 2);
        do {
            col  = (col == AREA_CELL_GRID_COLS - 1) ? 0 : col + 1;
            cell = row_base[col];
            if (cell != 0) {
                record = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4 + cell * 4;
                header = Port_ReadLE32(record - 4);
                ReturnIfZero(header >> 16);
                end    = record + ((header >> 16) * 4 - 4);
                cell_x = (header >> 8) & BYTE_MASK;
                cell_y = header & BYTE_MASK;
                while (record != end) {
                    PORT(if (!Area_CellCommandFits(record, end)) break;)
                    HOOK_BEGIN_FIELD_MODEL(record);
                    VIEWPORT_DRAW_RECORD(record, cell_x, cell_y, index, col_offset);
                    HOOK_END_FIELD_DRAW();
                    record += record[2] * 4;
                }
            }
            index++;
        } while (index < (AREA_CELL_GRID_COLS - col_offset * 2));
    }
}

/* Chooses the draw mode for the current scene, appends a 12-byte primitive, then re-links the scene's cached packet into the ordering-table slot selected by g_AreaDrawMode when the scene entry is live. */
/* func_80155D88 */
MATCH void Area_SceneAddPrim(s32 scene) {
    uptr*    slot;
    OT_TYPE* packet;
    P_TAG*   entry;
    s32      mode;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, AREA_TPAGE_Y);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, mode);
    entry = g_AreaCellPacketLists[scene][g_GfxBufferIndex + 2].head;
    if (entry != NULL) {
        slot   = (uptr*)&g_GfxOTHeads[g_AreaDrawMode];
        packet = (OT_TYPE*)*slot;
        setaddr(packet, entry);
        *slot = (uptr)g_AreaCellPacketLists[scene][g_GfxBufferIndex + 2].tail;
    }
}

/* Resolves a palette-tint request word (bits 8-15 the class, bit 0 the polarity): classes FA/FF compare the low byte with a reference byte, FC00 folds in the entry-0 UI state, FB00 tests g_AreaCameraAngle.vz against a 0x801-frame window at 0x200, and the low classes test a bit of the g_SaveData.scene_flag_rows row the class byte names. */
/* func_80155E7C */
MATCH s8 Area_TestCondition(s32 request) {
    s16 tag     = request;
    s32 shifted = Shl32(request, 16);

    if ((tag & 0xFF00) == 0x4000) {
        return tag & 0x1;
    }
    if ((tag & 0xFF00) == 0xFF00) {
        return g_AreaSceneScriptActive ^ (tag & 0x1);
    }
    if ((tag & 0xFF00) == 0xFE00) {
        return ((request & BYTE_MASK) ^ g_AreaSceneMode) == 0;
    }
    if ((tag & 0xFF00) == 0xFD00) {
        return ((request & BYTE_MASK) ^ g_GameArea.cell_type) != 0;
    }
    if ((tag & 0xFF00) == 0xFC00) {
        return (tag & 0x1) ^ ((g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_CAMERA_LOOK) |
                              (g_SysThreads[0].tail.game_entry.state == GAME_MODE_SHOP));
    }
    if ((tag & 0xFF00) == 0xFB00) {
        s32 bit = request & 0x1;

        if (((g_AreaCamera.angle.vz - ANGLE_45) & ANGLE_MASK) < 0x801) {
            return bit ^ 0x1;
        }
        return bit;
    }
    if ((tag & 0xFF00) == 0xFA00) {
        return ((request & BYTE_MASK) ^ g_SceneRecord.sbyte) == 0;
    }
    if ((tag & 0xFF00) < 0x2000) {
        return SYS_TestFlag(g_SaveData.scene_flag_rows[shifted >> 24], request & BYTE_MASK);
    }
    if ((tag & 0xFF00) < 0x4000) {
        return SYS_TestFlag(g_SaveData.scene_flag_rows[(shifted >> 24) & 0x1F], request & BYTE_MASK) == 0;
    }
    return tag & 0x1;
}

/* Projects the anchor vertex of each five-record part in the list at parts and, when it lands on screen, builds a textured quadrangle from the part's four vertex offsets and packed colour word, appending it to the ordering-table bucket its flag bits select. */
/* func_80156000 */
MATCH void Area_DrawPartQuads(ScenePart* parts, s32 shift_x, s32 shift_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    ScenePart* p;
    POLY_FT4*  prim;
    s32        i;
    s32        n;
    u32        mask;
    u8         ot;

    AREA_CHECK_PARTS_ORIGIN(parts, shift_x, shift_y);
    for (n = 1; n != parts->head.count; n += 5) {
        setVector(&verts[0], shift_x + parts[n].vertex.x * 2, shift_y + parts[n].vertex.y * 2, parts[n].raw);
        gte_ldv0(&verts[0]);
        gte_rtps();
        p    = &parts[n];
        prim = GFX_CURSOR(POLY_FT4);
        gte_stsxy2(&prim->x0);
        if (VIEWPORT_PART_VISIBLE_X(prim->x0, 0x63, 0x207U) && VIEWPORT_PART_VISIBLE_Y(prim->y0, 0x95, 0x1C1U)) {
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            for (i = 1; i < 4; i++) {
                setVector(&verts[i], shift_x + p[i].vertex.x * 2, shift_y + p[i].vertex.y * 2, p[i].raw);
            }
            gte_ldv3c(&verts[1]);
            Area_ApplyTileToQuad(parts[n + 4].raw, prim, 1);
            gte_rtpt();
            if (parts[n + 4].raw & 0x4000) {
                /* Per-arm: keeps the constant's load inside the loop. */
                mask = 0x40000000;
                ot   = GFX_LAYER_BATTLE_SCENE;
                if (parts[n + 4].raw & mask) {
                    ot = GFX_LAYER_BACKDROP;
                }
            } else {
                mask = 0x40000000;
                ot   = GFX_LAYER_FIELD_SCENE;
                if (!(parts[n + 4].raw & mask)) {
                    ot = g_AreaDrawMode;
                }
            }
            GFX_AddPrim(ot, sizeof(POLY_FT4));
            gte_stsxy3(&prim->x1, &prim->x2, &prim->x3);
        }
    }
}

/* Draws one textured quadrangle per five-word part in the list at parts: four vertices built from signed byte offsets around the projected origin, and a primitive code chosen from the part texture word. */
/* func_80156228 */
MATCH void Area_DrawQuad(ScenePart* parts, s32 origin_x, s32 origin_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    ScenePart* rec;
    POLY_FT4*  prim;
    s32        i;
    s32        n;

    AREA_CHECK_PARTS_ORIGIN(parts, origin_x, origin_y);
    n = 1;
    if (parts->head.count != 1) {
        do {
            rec = &parts[n];
            setVector(&verts[0], origin_x + rec[0].vertex.x * 2, origin_y + rec[0].vertex.y * 2, rec[0].raw);
            gte_ldv0(&verts[0]);
            gte_rtps();
            prim = GFX_CURSOR(POLY_FT4);
            gte_stsxy(&prim->x0);
            if (VIEWPORT_PART_VISIBLE_X(prim->x0, 0x3B, 0x1B7) && VIEWPORT_PART_VISIBLE_Y(prim->y0, 0x95, 0x1C1)) {
                SetPolyFT4(prim);
                SetShadeTex(prim, 0);
                for (i = 1; i < 4; i++) {
                    setVector(&verts[i], origin_x + rec[i].vertex.x * 2, origin_y + rec[i].vertex.y * 2, rec[i].raw);
                }
                gte_ldv3c(&verts[1]);
                Area_ApplyTileToQuad(rec[4].raw, prim, 1);
                gte_rtpt();
                GFX_AddPrim((rec[4].raw & 0x40000000) ? GFX_LAYER_BACKDROP : GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));
                gte_stsxy3(&prim->x1, &prim->x2, &prim->x3);
            }
            n += 5;
        } while (n != parts->head.count);
    }
}

/* Draws the shadowed sprite pairs of the field object at obj, positioned from the (x, y) map cell. */
/* func_8015642C */
MATCH void Area_DrawCellSpritePairs(u8* obj, s32 x, s32 y) {
    s32 depth;
    s32 flag;
    s32 order;
    s32 index;
    s32 tpage;
    /* FAKE: the reused colour byte goes to global allocation after this block-local byte takes v0. */
    FAKE_REG(u8, shade, "v1");
    s32       packet_size;
    u8        value;
    s32       part;
    s32       j;
    s32       z;
    s16*      screen;
    POLY_FT4* prim;
    /* FAKE: puts the packet step before the V steps and the top step in the branch slot. */
    FAKE_REG(POLY_FT4*, p, "s0");
    u8*        top;
    u8*        bottom;
    u8*        tops;
    s32        base;
    s32        corner_pair;
    s32        column_base;
    const u16* row_x;
    const u16* row_y;
    /* FAKE: keeps the scratchpad Y sample in t0 before the vector stores. */
    FAKE_REG(u16, vy, "t0");
    u16      vx;
    s32      sampled_z;
    SVECTOR* corners;
    s16*     scr;
    /* FAKE: keeps the row byte offset in v1 for both table rows. */
    FAKE_REG(s32, row_offset, "v1");
    const u8* table;
    s32*      cell;
    u16       depth_delta;
    s32       depth_offset;
    SVECTOR*  vector_2;
    SVECTOR*  vector_3;
    SVECTOR*  vector_0;

    if ((*(u32*)obj >> 28) != 0) {
        order = GFX_LAYER_FIELD_SCENE;
    } else {
        order = g_AreaDrawMode;
    }
    index                       = (obj[3] & 0xF) - 1;
    g_ScratchPad.cells.words[0] = Shl32(x - 0x81, 7);
    g_ScratchPad.cells.words[1] = Shl32(y - 0x80, 7);
    sampled_z                   = -((s16)Area_HeightSample(Shl32(x - 1, 0x10), Shl32(y, 0x10)) / 2);
    vector_2                    = &g_ScratchPadVectors[2];
    vector_3                    = vector_2 + 1;
    vector_0                    = vector_2 - 2;
    /* FAKE: finishes the three argument addresses before narrowing the sampled Z. */
    FAKE_ORDER_FENCE();
    screen                      = g_ScratchPadScreen;
    vx                          = g_ScratchPad.cells.halves[0];
    vy                          = g_ScratchPad.cells.words[1];
    depth_offset                = index * 2;
    z                           = (s16)sampled_z;
    g_ScratchPad.cells.words[2] = z;
    g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = vx;
    g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = vy;
    depth_delta                                           = *(u16*)((u8*)g_SpriteCellHeights + depth_offset);
    /* FAKE: keeps the vz pairs behind the vx and vy stores; pure C lifts them to the top of the block. */
    FAKE_BARRIER();
    g_ScratchPadVectors[1].vz = g_ScratchPadVectors[3].vz = z;
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[2].vz = z - depth_delta;
    RotTransPers3(vector_2, vector_3, vector_0, (s32*)screen, (s32*)(screen + 2), (s32*)(screen + 4), &depth, &flag);
    /* FAKE: keeps the cell index in s4 and the primitive base in s5. */
    FAKE_USE(index);
    if (VIEWPORT_PART_VISIBLE_X(screen[0], 0x50, 0x1E1U) &&
        VIEWPORT_SPRITE_PAIR_VISIBLE_Y(g_ScratchPadScreen[3], g_ScratchPadScreen[1])) {
        part = 0;
        if (part < g_SpriteCellPartCounts[index]) {
            scr = g_ScratchPadScreen;
            do {
                /* FAKE: a second set keeps the corner vector base out of the loop pass. */
                corners = &g_ScratchPadVectors[0];
                j       = 0;
                tops    = (u8*)g_SpriteCellTopV;
                base    = index * 2;
                bottom  = (u8*)&g_SpriteCellBottomV[base];
                prim    = (POLY_FT4*)g_GfxPrimCursor;
                top     = (u8*)(base + tops);
                for (p = prim; j < 2; p++, bottom++, top++, j++) {
                    /* FAKE: set in the pair loop, the size moves out twice and raises the loop pass's bar for the values after it. */
                    packet_size = sizeof(POLY_FT4);
                    SetPolyFT4(p);
                    SetShadeTex(p, 0);
                    p->x2 = scr[0];
                    p->y2 = scr[1];
                    p->x3 = scr[2];
                    p->y3 = scr[3];
                    /* Non-const casts keep GCC 2.7.2 from hoisting these .rodata loads out of the pair loop. */
                    value = ((u8*)g_SpriteCellLeftU)[index];
                    p->u0 = p->u2 = value;
                    value         = ((u8*)g_SpriteCellRightU)[index];
                    p->u1 = p->u3 = value;
                    value         = *top;
                    p->v0 = p->v1 = value;
                    shade         = *bottom;
                    value         = GFX_COLOR_NEUTRAL;
                    p->r0 = p->g0 = p->b0 = value;
                    p->v2 = p->v3 = shade;
                    p->clut       = getClut(((u8*)g_SpriteCellCluts)[index], STAGE_PALETTE_Y + 3);
                    tpage         = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
                    p->tpage      = tpage;
                    GFX_AddPrim((u8)order, packet_size);
                }
                j    = 0;
                cell = g_ScratchPad.cells.words;
                /* FAKE: the two fences keep the scratchpad base, the first row and the column base in source order. */
                FAKE_ORDER_FENCE();
                table      = (const u8*)g_SpriteCellCornerX;
                row_offset = (base + index) * 4;
                row_x      = (const u16*)(row_offset + table);
                FAKE_ORDER_FENCE();
                column_base = part * 2;
                table       = (const u8*)g_SpriteCellCornerY;
                row_y       = (const u16*)(row_offset + table);
                /* FAKE: a later use of base keeps the row offset in the part loop. */
                z           = base;
                for (; j < 4; j++) {
                    corner_pair               = j >> 1;
                    g_ScratchPadVectors[j].vx = row_x[column_base + corner_pair] + cell[0];
                    g_ScratchPadVectors[j].vy = row_y[column_base + corner_pair] + cell[1];
                }
                corners = &g_ScratchPadVectors[0];
                RotTransPers4(corners, corners + 1, corners + 2, corners + 3, (s32*)&prim[0].x0, (s32*)&prim[0].x1,
                              (s32*)&prim[1].x0, (s32*)&prim[1].x1, &depth, &flag);
                part++;
            } while (part < g_SpriteCellPartCounts[index]);
        }
    }
}

/* Builds the projected quad for one map cell's texture entry, stages the primitive, and appends it to the ordering table. */
/* func_8015684C */
MATCH void Area_DrawCellQuad(u32* record, s32 cell_x, s32 cell_y) {
    AreaCellCorners* cell;
    AreaCellCorners* row;
    POLY_FT4*        prim;
    SVECTOR*         vert;
    SVECTOR          v[QUAD_VERTEX_COUNT];
    s32              flag;
    s32              p;
    s32              x;
    s32              y;
    u16              y_edge;
    s32              z;
    u8               state;

    if ((*record >> 0x1C) != 0) {
        state = GFX_LAYER_FIELD_SCENE;
    } else {
        state = g_AreaDrawMode;
    }
    row     = AREA_MAP_CELLS + cell_y * g_AreaMapBundle.width;
    cell    = (AreaCellCorners*)(cell_x * 4 + (uptr)row);
    x       = Shl32(cell_x - 128, 7);
    v[0].vx = v[2].vx = x - AREA_CELL_HALF;
    prim              = GFX_CURSOR(POLY_FT4);
    y                 = Shl32(cell_y - 128, 7);
    y_edge            = y - AREA_CELL_HALF;
    v[0].vy = v[2].vy = y | AREA_CELL_HALF;
    z                 = cell->corner_pair[1];
    v[1].vx = v[3].vx = x | AREA_CELL_HALF;
    v[1].vy = v[3].vy = y_edge;
    z                 = -((z & BYTE_MASK) << 4);
    vert              = &v[0];
    v[2].vz           = z;
    v[0].vz           = z - 128;
    z                 = -((u8)cell->corner_height[1] << 4);
    v[3].vz           = z;
    v[1].vz           = z - 128;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(vert, &v[1], &v[2], &v[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                  &flag);
    Area_ApplyTileToQuad(0xB1800110u, prim, 1);
    GFX_AddPrim(state, sizeof(POLY_FT4));
}

/* Draws eight stacked quads over a cell, each wider and lower than the last, swaying with the frame count. */
/* func_801569B8 */
MATCH void Area_DrawCellPlume(u8* record, s32 cell_x, s32 cell_y) {
    s32       p;
    s32       flag;
    POLY_FT4* prim;
    s32       i;
    s32       phase;
    s32       spread;
    s32       sway;
    s32       swing;
    s32       step;
    s32       jitter;
    s32       height;
    SVECTOR*  corners;
    s32       z;
    s32       wave;

    height  = Area_HeightSample(TO_COORD(cell_x - 1), TO_COORD(cell_y)) / 2;
    height  = -height;
    cell_x  = Shl32(cell_x - 0x81, 7);
    cell_y  = Shl32(cell_y - 0x80, 7);
    i       = 0;
    corners = g_ScratchPadVectors;
    phase   = g_FrameCount & 7;
    z       = (s16)height - phase * 8;
    wave    = phase;
    for (; i < 8; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        jitter = VIEWPORT_PLUME_JITTER(record, cell_x, cell_y, i);
        swing  = abs(16 - (s32)((g_FrameCount & 0x1FFF) >> 8));
        step   = i * 32;
        step += 32;
        spread                 = phase * 4 + step + jitter;
        sway                   = wave * swing / 10;
        SPAD(0)->vectors[0].vz = z;
        SPAD(0)->vectors[1].vz = z;
        SPAD(0)->vectors[2].vz = z;
        SPAD(0)->vectors[3].vz = z;
        corners[0].vx          = cell_x - spread + sway;
        SPAD(0)->vectors[0].vy = cell_y - spread - sway;
        corners[1].vx          = cell_x + spread + sway;
        SPAD(0)->vectors[1].vy = cell_y - spread - sway;
        corners[2].vx          = cell_x - spread + sway;
        SPAD(0)->vectors[2].vy = cell_y + spread - sway;
        corners[3].vx          = cell_x + spread + sway;
        SPAD(0)->vectors[3].vy = cell_y + spread - sway;
        RotTransPers4(&corners[1], &corners[2], &corners[3], &corners[0], (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, (s32*)&prim->x0, &p, &flag);
        Area_ApplyTileToQuad((((7 - i) * 8 + (7 - phase)) / 4) << 19 | 0xBA009124, prim, 1);
        GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
        z -= 0x40;
        wave += 8;
    }
}

/* Draws the part list of one scene record: per run it builds an FT4 primitive from four packed cells (byte offsets around the origin), projects the quad, picks one of the run's animation frames from g_FrameCount modulo the run length and queues it. */
/* func_80156C18 */
MATCH void Area_DrawPartAnimation(ScenePart* parts, s32 origin_x, s32 origin_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    ScenePart* run;
    POLY_FT4*  prim;
    s32        depth;
    s32        flag;
    s32        i;
    s32        n;
    u32        skip;

    AREA_CHECK_PARTS_ORIGIN(parts, origin_x, origin_y);
    n = 1;
    if (parts->head.count != 1) {
        do {
            ReturnIfOob(n + QUAD_VERTEX_COUNT, parts->head.count);
            prim = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            for (i = 0; i < 4; i++) {
                setVector(&verts[i], origin_x + parts[n].vertex.x * 2, origin_y + parts[n].vertex.y * 2, parts[n].raw);
                n++;
            }
            RotTransPers4(&verts[1], &verts[2], &verts[3], &verts[0], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          (s32*)&prim->x0, &depth, &flag);
            i = 0;
            ReturnIfZero(parts[n].pick.table);
            PORT(if (n + ((parts[n].pick.extra + 5) >> 2) + parts[n].pick.extra > parts->head.count) return;)
            skip = g_FrameCount % parts[n].pick.table;
            run  = &parts[n];
        scan:
            ReturnIfOob(i, run->pick.extra);
            if ((s32)skip >= PORT_EXPR(*(i + run->pick.limit), ((const u8*)parts)[n * sizeof(ScenePart) + 2 + i])) {
                i++;
                goto scan;
            }
            skip = (u32)(run->pick.extra + 5) >> 2;
            Area_ApplyTileToQuad((run + skip)[i].raw, prim, 1);
            n += skip + run->pick.extra;
            GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
        } while (n != parts->head.count);
    }
}

/* When the low 12 bits of the prim_slot of the rotated g_AreaCells entry are set they go to Area_CellDrawQuad with the slot byte minus 0x10. */

/* func_80156E00 */
MATCH void Area_CellDrawAtPoint(u8* unit, s32 x, s32 y) {
    s32 dx;
    s32 dy;
    s32 row;
    s32 col;
    s32 one;
    s32 next;
    s32 cell;

    AREA_CELL_GRID_COORDS(x, y, g_AreaMap.tile_origin_x, dx, dy, row, col, next, one, return);
    cell = g_AreaCells[row][col].prim_slot & AREA_CELL_PRIM_MASK;
    if (cell != 0) {
        Area_CellDrawQuad(unit[3] - 0x10, cell);
    }
}

/* Copies the four vertex pairs of the g_AreaCellPrims rows that the mask bits select (1, 2, 4: the row, its pad2 and pad1 links) into one flat quad. */
/* func_80156ED4 */
MATCH void Area_CellDrawQuad(s32 mask, s32 index) {
    POLY_F4*  prim;
    u16*      color;
    POLY_FT4* record;
    s32       bit;

    ReturnIfOob(index, DECOMP_CELL_STORAGE);
    ReturnIfOob(g_GfxBufferIndex, GFX_BUFFER_COUNT);
    for (bit = 1; bit < 8; bit <<= 1) {
        if (!(mask & bit)) {
            continue;
        }
        prim = GFX_CURSOR(POLY_F4);
        SetPolyF4(prim);
        switch (bit) {
            case AREA_CELL_LAYER_BASE:
                record = &g_AreaCellPrims[index][g_GfxBufferIndex];
                break;
            case AREA_CELL_LAYER_MID:
                ReturnIfOob(g_AreaCellPrims[index][1].pad2, DECOMP_CELL_STORAGE);
                record = &g_AreaCellPrims[g_AreaCellPrims[index][1].pad2][g_GfxBufferIndex];
                break;
            default:
                ReturnIfOob(g_AreaCellPrims[index][1].pad1, DECOMP_CELL_STORAGE);
                record = &g_AreaCellPrims[g_AreaCellPrims[index][1].pad1][g_GfxBufferIndex];
                break;
        }
        LOWU(prim->x0) = LOWU(record->x0);
        LOWU(prim->x1) = LOWU(record->x1);
        LOWU(prim->x2) = LOWU(record->x2);
        LOWU(prim->x3) = LOWU(record->x3);
        /* FAKE: the constant address form keeps the retail base materialization (the symbol form changes it). */
        color          = AREA_MAP_BUNDLE->color + (mask >> 3);
        setRGB0(prim, ((*color & 0x1F) * 8), ((*color >> 2) & 0xF8), ((*color >> 7) & 0xF8));
        GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_F4));
    }
}

/* Draws one Gouraud-shaded quadrangle per eight-record part in the list at parts: four vertices built from signed byte offsets around the projected origin, four packed RGBA colours, and a draw mode selected from the first colour's tpage bits. */
/* func_8015707C */
MATCH void Area_DrawGouraudQuads(ScenePart* parts, s32 shift_x, s32 shift_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    SVECTOR*   v;
    s32        flag;
    s32        p;
    ScenePart* rec;
    POLY_G4*   prim;
    s32        n;
    s32        i;
    s32        mode;

    AREA_CHECK_PARTS_ORIGIN(parts, shift_x, shift_y);
    n = 1;
    if (parts->head.count != 1) {
        v   = verts;
        rec = &parts[1];
        do {
            BreakIfOob(n + 7, parts->head.count);
            mode = getTPage(TPAGE_DEPTH_8BIT, rec[4].color.tpage, AREA_TPAGE_X, AREA_TPAGE_Y);
            GFX_ADD_DITHERED_DRAW_MODE(g_AreaDrawMode, mode);
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            for (i = 0; i < 4; i++, rec++, n++) {
                setVector(&v[i], shift_x + parts[n].vertex.x * 2, shift_y + parts[n].vertex.y * 2, parts[n].raw);
            }
            RotTransPers4(&verts[1], &verts[2], &verts[3], &verts[0], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          (s32*)&prim->x0, &p, &flag);
            SetSemiTrans(prim, (rec[0].raw >> 31));
            setRGB0(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB1(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB2(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB3(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            n += 4;
            GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_G4));
        } while (n != parts->head.count);
    }
    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, AREA_TPAGE_Y);
    GFX_ADD_LAYER_DRAW_MODE(g_AreaDrawMode, mode);
}

/* Merged from area_draw_parts.c */
/* The area part draw, scene sprite, cell sides and bundle opcodes. */

#define PALETTE_TINT_DELTA_COUNT   4
#define CELL_WRITE_PAD_WORDS       2
#define MOVE_ENTRY_PAD_BYTES       3
#define AREA_RECT_HEADER_PAD_BYTES 2

/* Draws the textured quads in part_list: builds the local position and rotation vectors, then per 0x18-byte part pushes the GTE matrix, rotates the part, emits a POLY_FT4 with four packed texture coordinates and appends it with the part's draw mode. */
/* func_80157358 */
MATCH void Area_DrawParts(ScenePart* part_list, s32 x, s32 y) {
    SVECTOR   pos;
    SVECTOR   rot;
    SVECTOR   part_rotation;
    SVECTOR   uv[QUAD_VERTEX_COUNT];
    MATRIX    matrix;
    s32       flag;
    s32       p;
    POLY_FT4* prim;
    s32       scale;
    s32       part_word_offset;
    s32       vertex_index;
    u32       packed_uv;
    u32       shifted_uv;
    u32*      part_words;
    SVECTOR*  vertex;
    s32       coordinate;
    s32       signed_coordinate;
    s32       draw_mode;

    if ((Shl32(Area_TestCondition(part_list[0].head.id), 24)) == 0) {
        return;
    }
    ReturnIfOob(2, part_list[0].head.count);
    setVector(&pos, (Shl32(x - 0x80, 0x7)) + part_list[1].vertex.x * 2,
              (Shl32(y - 0x80, 7)) + part_list[1].vertex.y * 2, part_list[1].raw);
    scale = (g_FrameCount & 0xFFF) * 4;
    setVector(&rot, (part_list[2].raw >> 0x14 & 0x3FF) * scale, (part_list[2].raw >> 0xA & 0x3FF) * scale,
              (part_list[2].raw & 0x3FF) * scale);
    for (part_word_offset = 3; part_word_offset != (part_list[0].head.count); part_word_offset += 6) {
        BreakIfOob(part_word_offset + 5, part_list[0].head.count);
        PushMatrix();
        setVector(&part_rotation, (rot.vx + (((part_list[part_word_offset].raw) >> 0x12) & 0xFFC)) & ANGLE_MASK,
                  (rot.vy + (((part_list[part_word_offset].raw) >> 8) & 0xFFC)) & ANGLE_MASK,
                  (rot.vz + (((part_list[part_word_offset].raw) & 0x3FF) * 4)) & ANGLE_MASK);
        RotTransMatrix(&pos, matrix, &flag);
        Camera_SetModelMatrix(&part_rotation, &matrix);
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        part_words = ((u32*)part_list) + part_word_offset;
        for (vertex_index = 0; vertex_index < 4; vertex_index++) {
            vertex     = &uv[vertex_index];
            packed_uv  = part_words[1 + vertex_index];
            coordinate = (packed_uv >> 0x14);
            vertex->vx = coordinate;
            if (coordinate & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vx        = signed_coordinate;
            }
            packed_uv  = part_words[1 + vertex_index];
            shifted_uv = packed_uv >> 0xA;
            coordinate = (shifted_uv & 0x3FF);
            vertex->vy = coordinate;
            if (shifted_uv & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vy        = signed_coordinate;
            }
            packed_uv  = part_words[1 + vertex_index];
            coordinate = (packed_uv & 0x3FF);
            vertex->vz = coordinate;
            if (packed_uv & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vz        = signed_coordinate;
            }
        }

        RotTransPers4(&uv[1], &uv[2], &uv[3], &uv[0], (s32*)(&prim->x1), (s32*)(&prim->x2), (s32*)(&prim->x3),
                      (s32*)(&prim->x0), &p, &flag);
        Area_ApplyTileToQuad(part_list[part_word_offset + 5].raw, prim, 1);
        draw_mode = 6;
        if ((part_list[part_word_offset + 5].raw & 0x40000000) == 0) {
            draw_mode = g_AreaDrawMode;
        }
        GFX_AddPrim(draw_mode, sizeof(*prim));
        PopMatrix();
    }
}

/* No-op (empty body in retail). */
/* func_8015763C */
MATCH void Area_CellDrawNone(void) {
}

/* Keeps the low 24 bits of the word at record and forces its top byte to 0x25, then runs the (MAP_BUNDLE_BASE + 0x00)-bundle list entry that g_AreaMapBundle.object_list_28 plus the word's low halfword selects. */
/* func_80157644 */
MATCH void Area_RetagBundle25AndRun(u32* record, s32 unused_x, s32 unused_y) {
    u32 word;

    SLUS_RETAG_BUNDLE_AND_RUN(0x25000000);
}

/* Keeps the low 24 bits of the word at record and forces its top byte to 0x23, then runs the (MAP_BUNDLE_BASE + 0x00)-bundle list entry that g_AreaMapBundle.object_list_28 plus the word's low halfword selects. */
/* func_801576A0 */
MATCH void Area_RetagBundle23AndRun(u32* record, s32 unused_x, s32 unused_y) {
    u32 word;

    SLUS_RETAG_BUNDLE_AND_RUN(0x23000000);
}

/* One word of a cell patch list: the list header, a patch head (row, column, selector bits and the patch type in the top byte) or a patch value. */
typedef union AreaPatchWord {
    u32 word;

    struct {
        s16 request;
        u16 count;
    } header;

    struct {
        u8 row;
        u8 column;
        u8 pad_02;
        u8 type;
    } head;
} AreaPatchWord;

/* Applies a cell patch list. */
/* func_801576FC */
MATCH void Area_ApplyCellPatches(u8* record) {
    AreaPatchWord* list = (AreaPatchWord*)record;
    AreaPatchWord* entry;
    POLY_FT4*      prim;
    u32*           dest;
    u32*           slot;
    u32*           cells;
    u32            word;
    s32            i;
    s32            cond;
    s32            count;
    s32            row;
    s32            column;
    s32            type;
    s32            id;
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);

    i     = 0;
    cond  = Area_TestCondition(list->header.request);
    count = list->header.count;
    list++;
    if (count == 0) {
        return;
    }
    do {
        entry  = &list[i];
        word   = entry->word;
        column = entry->head.column;
        row    = word & BYTE_MASK;
        PORT(if (!GridInBounds(column, row, g_AreaMapBundle.width, g_AreaMapBundle.height)) return;)
        ReturnIfOob(i + 1, count);
        switch (word >> 24) {
            case AREA_PART_PATCH_TILE:
                ReturnIfOob(i + cond + 1, count);
                dest  = &AREA_MAP_TILES[*(AREA_MAP_GRID + column + row * AREA_MAP_BUNDLE->width)];
                slot  = dest + ((word >> 16) & 0xF);
                *slot = entry[cond + 1].word;
                i++;
            case AREA_PART_PATCH_QUAD:
                type = (entry->word >> 20) & 0xF;
                id   = Area_CellGetId(column, row);
                if (id != 0) {
                    ReturnIfOob((entry - list) + cond + 1, count);
                    ReturnIfOob(id, DECOMP_CELL_STORAGE);
                    ReturnIfOob(g_GfxBufferIndex, GFX_BUFFER_COUNT);
                    switch (type) {
                        case 0:
                            prim = &g_AreaCellPrims[id][g_GfxBufferIndex];
                            break;
                        case 1:
                            ReturnIfOob(g_AreaCellPrims[id][1].pad2, DECOMP_CELL_STORAGE);
                            prim = &g_AreaCellPrims[g_AreaCellPrims[id][1].pad2][g_GfxBufferIndex];
                            break;
                        default:
                            ReturnIfOob(g_AreaCellPrims[id][1].pad1, DECOMP_CELL_STORAGE);
                            prim = &g_AreaCellPrims[g_AreaCellPrims[id][1].pad1][g_GfxBufferIndex];
                            break;
                    }
                    Area_ApplyTileToQuad(entry[cond + 1].word, prim, 1);
                }
                i += 2;
                break;
            case AREA_PART_PATCH_CELL:
                ReturnIfOob(i + cond + 1, count);
                cells                    = (u32*)AREA_MAP_CELLS + row * g_AreaMapBundle.width;
                slot                     = (u32*)(column * 4 + (uptr)cells);
                *slot                    = entry[cond + 1].word;
                g_AreaCameraRefreshCount = 2;
                i += 3;
                break;
            default:
                ReturnIfNull(g_AreaCellCodes);
                *(g_AreaCellCodes + column + row * g_AreaMapBundle.width) = entry[1].word >> ShiftMask((cond * 16));
                i += 2;
                break;
        }
    } while (i < count);
}

typedef struct AreaSceneSpriteRecord {
    s16 condition; /* 0x00 */
    u8  pad_02[SCENE_SPRITE_PAD_BYTES];

    union {
        s32 raw;

        struct {
            s16 z;
            s8  dy;
            s8  dx;
        } parts;
    } origin; /* 0x04 */

    u8 period;                                   /* 0x08 */
    u8 frame_count;                              /* 0x09 */
    u8 thresholds[SCENE_SPRITE_THRESHOLD_COUNT]; /* 0x0A */
} AreaSceneSpriteRecord;

ASSERT_OFFSET(AreaSceneSpriteRecord, origin, 0x04);
ASSERT_OFFSET(AreaSceneSpriteRecord, period, 0x08);
ASSERT_SIZE(AreaSceneSpriteRecord, 0x0C);

typedef struct AreaSceneSpriteFrame {
    u8 pad_00[SCENE_SPRITE_FRAME_PAD_BYTES];

    union {
        u32 raw;

        struct {
            s8 x_offset;
            s8 width;
            s8 y_offset;
            s8 height;
        } parts;
    } box; /* 0x08 */

    u32 tile; /* 0x0C */
} AreaSceneSpriteFrame;

ASSERT_OFFSET(AreaSceneSpriteFrame, box, 0x08);
ASSERT_OFFSET(AreaSceneSpriteFrame, tile, 0x0C);
ASSERT_SIZE(AreaSceneSpriteFrame, 0x10);

/* Draws one sprite of a scene record as an FT4 primitive: projects the record origin, skips it when it falls outside the screen margin, picks an animation frame from g_FrameCount modulo the frame count and sizes the quad from the frame's byte offsets, scaled by the projected depth. */
/* func_801579A8 */
MATCH void Area_SceneDrawSprite(u8* record, s32 origin_x, s32 origin_y) {
    POLY_FT4*             prim;
    AreaSceneSpriteFrame* frame;
    s32                   z;
    s32                   i;
    s32                   n;
    s32                   x;
    s32                   y;
    s32                   depth;
    s32                   flag;

    if ((Shl32(Area_TestCondition(((AreaSceneSpriteRecord*)record)->condition), 24)) == 0) {
        return;
    }
    setVector(g_ScratchPadVectors,
              (Shl32(origin_x - 0x80, 0x7)) + ((AreaSceneSpriteRecord*)record)->origin.parts.dx * 2,
              (Shl32(origin_y - 0x80, 7)) + ((AreaSceneSpriteRecord*)record)->origin.parts.dy * 2,
              ((AreaSceneSpriteRecord*)record)->origin.raw);
    /* FAKE: retail reads D_1F800034 as u16[]. */
    z = RotTransPers(g_ScratchPadVectors, (s32*)((u16*)g_ScratchPad.screen), &depth, &flag);
    if (VIEWPORT_SCENE_CULL_X(((u16*)g_ScratchPad.screen)[0])) {
        return;
    }
    /* FAKE: retail reads D_1F800034 as u16[]. */
    if (VIEWPORT_SCENE_CULL_Y(((u16*)g_ScratchPad.screen)[1])) {
        return;
    }
    i = 0;
    if (z == 0) {
        return;
    }
    ReturnIfZero(record[8]);
    n = g_FrameCount % record[8];
    while (1) {
        ReturnIfOob(i, record[9]);
        if (n < record[0xA + i]) {
            break;
        }
        i++;
    }
    prim = GFX_CURSOR(POLY_FT4);
    n    = (u32)(record[9] + 5) >> 2;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    /* FAKE: integer address arithmetic keeps the retail add order and reuses the index register. */
    frame    = (AreaSceneSpriteFrame*)((Shl32(i, 3)) + ((Shl32(n, 2)) + (sptr)record));
    /* FAKE: retail reads D_1F800034 as u16[]. */
    x        = ((u16*)g_ScratchPad.screen)[0] - frame->box.parts.x_offset * 1125 / z;
    prim->x0 = prim->x2 = x;
    x += (s8)(frame->box.raw >> 8) * 1125 / z;
    prim->x1 = prim->x3 = x;
    /* FAKE: retail reads D_1F800034 as u16[]. */
    y                   = ((u16*)g_ScratchPad.screen)[1] - frame->box.parts.y_offset * 1125 / z;
    prim->y0 = prim->y1 = y;
    y += frame->box.parts.height * 1125 / z;
    prim->y2 = prim->y3 = y;
    Area_ApplyTileToQuad(frame->tile, prim, 1);
    GFX_AddPrim((frame->tile & 0x40000000) ? GFX_LAYER_FIELD_SCENE : g_AreaDrawMode, sizeof(POLY_FT4));
}

/* The signed height of corner 0 to 3 of a map cell word: one byte each, corner 0 lowest. */
#define MAP_CELL_CORNER_HEIGHT(word, corner) (Shl32((word), (3 - (corner)) * BYTE_WIDTH) >> 3 * BYTE_WIDTH)

/* Draws the wall quads between a map cell and its left or upper neighbour; the record's byte 3 picks one side or both. */
/* func_80157CE4 */
MATCH void Area_CellDrawSides(u8* record, s32 cell_x, s32 cell_y) {
    SVECTOR          v[QUAD_VERTEX_COUNT];
    s32              p;
    s32              flag;
    AreaCellCorners* cell;
    AreaCellCorners* other;
    AreaCellCorners* row;
    POLY_FT4*        prim;
    s32              count;
    s32              side;
    s32              type;

    type = (u32)(record[3] - 63) >> 1;
    if (type < 4) {
        count = 1;
        side  = type;
    } else {
        count = 2;
        side  = (type - 4) * 2;
    }
    row     = AREA_MAP_CELLS + cell_y * g_AreaMapBundle.width;
    cell    = (AreaCellCorners*)(cell_x * 4 + (uptr)row);
    cell_x  = (Shl32(cell_x - 128, 7)) - 64;
    v[0].vx = v[2].vx = cell_x;
    cell_y            = (Shl32(cell_y - 128, 7)) - 64;
    v[0].vy = v[2].vy = cell_y;
    while (count > 0) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        v[1].vx = v[3].vx = (side & 1) ? cell_x : cell_x + 128;
        v[1].vy = v[3].vy = cell_y + ((side & 1) << 7);
        if (side & 1) {
            if ((MAP_CELL_CORNER_HEIGHT(cell[0].word, 0) < MAP_CELL_CORNER_HEIGHT(cell[-1].word, 1)) ||
                (MAP_CELL_CORNER_HEIGHT(cell[-1].word, 3) > MAP_CELL_CORNER_HEIGHT(cell[0].word, 2))) {
                v[2].vz = -(Shl32(MAP_CELL_CORNER_HEIGHT(cell[-1].word, 1), 4));
                v[3].vz = -(Shl32(MAP_CELL_CORNER_HEIGHT(cell[-1].word, 3), 4));
            } else {
                v[2].vz = -(Shl32(MAP_CELL_CORNER_HEIGHT(cell[0].word, 0), 4));
                v[3].vz = -(Shl32((s8)cell->corner_pair[1], 4));
            }
        } else {
            other = cell - g_AreaMapBundle.width;
            if ((MAP_CELL_CORNER_HEIGHT(cell[0].word, 0) < MAP_CELL_CORNER_HEIGHT(other[0].word, 2)) ||
                (MAP_CELL_CORNER_HEIGHT(other[0].word, 3) > MAP_CELL_CORNER_HEIGHT(cell[0].word, 1))) {
                v[2].vz = -(Shl32(MAP_CELL_CORNER_HEIGHT(other[0].word, 2), 4));
                v[3].vz = -(Shl32(other->corner_height[3], 4));
            } else {
                v[2].vz = -(Shl32(MAP_CELL_CORNER_HEIGHT(cell[0].word, 0), 4));
                v[3].vz = -(Shl32(MAP_CELL_CORNER_HEIGHT(cell[0].word, 1), 4));
            }
        }
        v[0].vz = v[2].vz - 128;
        v[1].vz = v[3].vz - 128;
        RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &p, &flag);
        count--;
        Area_ApplyTileToQuad(g_AreaCellSideParts[side], prim, 1);
        side++;
        GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
    }
}

typedef union AreaBundleRecordWord {
    u32 word;
    u16 u16_val;
    s16 s16_val;

    struct {
        u16 lo;
        u16 hi;
    } half;

    AreaMapListHeader header;
} AreaBundleRecordWord;

/* Mirrors bit 0 of g_ScenarioState.flags_01 into g_AreaSceneScriptActive, walks the bundle's opcode list g_AreaMapBundle.opcode_list_offset through the g_BundleOpcodes handlers (opcode = low six bits of byte +3, byte +2 the stride), marks the palette dirty via Area_PaletteCycle, then walks g_AreaMapBundle.object_list_28 through Area_ApplyCellPatches; both stop at a zero terminator. */
/* func_80157F98 */
MATCH void Area_BundleRunOpcodes(void) {
    u8* record;
    u8  opcode;

    record                  = AREA_MAP_BYTES + g_AreaMapBundle.opcode_list_offset * 4;
    g_AreaSceneScriptActive = g_ScenarioState.flags_01 & 0x1;
    while (Port_ReadLE32(record) != 0) {
        ReturnIfZero(((AreaMapListHeader*)record)->size);
        opcode = record[3] & BUNDLE_OPCODE_MASK;
        BreakIfOob(opcode, BUNDLE_OPCODE_COUNT);
        if (!HOOK_EVENT(HOOK_MAP_OPCODE, opcode)) {
            SYS_DISPATCH_CHECKED_1(g_BundleOpcodes, BUNDLE_OPCODE_COUNT, opcode, record);
        }
        record += record[2] * 4;
    }
    Area_PaletteCycle();
    record = AREA_MAP_BYTES + g_AreaMapBundle.object_list_28 * 4;
    while (Port_ReadLE32(record) != 0) {
        Area_ApplyCellPatches(record);
        record += Port_ReadLE16(record + 2) * 4 + 4;
    }
}

/* Walks the bundle record list from g_AreaMapBundle.record_list_offset: a 0x80 record picks the sub-record that the g_FrameCount serial modulo the low byte selects and copies its eight palette words to g_GraphicsPaletteDest, raising the palette stage serial. */
/* func_801580A4 */
MATCH void Area_PaletteCycle(void) {
    u32* record;
    u32* dest;
    u32* src;
    u32  header;
    u32  entry;
    s32  select;
    s32  i;
    u32  tag;
    u32  type;

    record = AREA_MAP_SECTION(g_AreaMapBundle.record_list_offset);
    while (*record != 0) {
        header = *record;
        ReturnIfZero((header >> 16) & BYTE_MASK);
        type = header >> 24;
        tag  = 0x80;
        /* FAKE: retail reloads the 0x80 tag each record. */
        FAKE_OPAQUE(tag);
        if (type == tag) {
            ReturnIfZero(header & BYTE_MASK);
            select = (g_FrameCount % (header & BYTE_MASK)) + 1;
            src    = record + 1;
            do {
                PORT(if (src - record >= ((header >> 16) & BYTE_MASK)) return;)
                entry = *src++;
            } while ((s32)(entry >> 24) < select);
            ReturnIfOob((entry >> 4) & BYTE_MASK, AREA_PALETTE_ROWS);
            ReturnIfOob((entry >> 16) & BYTE_MASK, AREA_PALETTE_ROWS);
            i    = 0;
            dest = (u32*)((u8*)g_GraphicsPaletteDest + (((entry >> 4) & BYTE_MASK) << 9) + ((entry & 0xF) << 5));
            src  = (u32*)((u8*)g_GraphicsPaletteDest + (((entry >> 16) & BYTE_MASK) << 9) + ((entry >> 7) & 0x1E0));
            do {
                *dest++ = *src++;
                i++;
            } while (i < 8);
            g_GfxPalettePending = 1;
        }
        record += ((u8*)record)[2];
    }
}

typedef union PaletteTint {
    u32 raw;
    s8  deltas[PALETTE_TINT_DELTA_COUNT];
} PaletteTint;

/* func_801581B4 */
MATCH void Area_ReadTintRecord(u8* record) {
    PaletteTint tint;
    u32         masks;
    u32         lo;
    u32         hi;
    s32         red;
    s32         green;
    s32         blue;
    s8          found;

    found = Area_TestCondition(*(s16*)record);
    record += 4;
    masks = *(u32*)record;
    record += 4;
    lo = masks & HALF_MASK;
    hi = masks >> 16;
    if (found) {
        tint.raw = *(u32*)record;
        red      = tint.deltas[0];
        green    = tint.deltas[1];
        blue     = tint.deltas[2];
    } else {
        blue  = 0;
        green = 0;
        red   = 0;
    }
    Area_PaletteApplyTint(lo, hi, red, green, blue);
}

/* Shifts the 12 palette planes that the mask pair selects (row mask the 0x200-byte plane, column mask the 16-cell rows): each nonzero 15-bit channel is offset by red, green and blue and clamped to 1..0x1F, into the working copy of the 0x600 offset slice, marking the palette dirty. */
/* func_8015822C */
MATCH void Area_PaletteApplyTint(s32 column_mask, s32 row_mask, s32 red, s32 green, s32 blue) {
    s32  plane;
    s32  row;
    s32  cell_index;
    s32  r;
    s32  g;
    s32  b;
    u16* src;
    u16* dest;
    u16* s;
    u16* d;
    u16  cell;

    plane = 3;
    dest  = MEM_PTR(u16, AREA_PALETTE_UPLOAD_ROW(3));
    src   = MEM_PTR(u16, AREA_PALETTE_ARENA_33E00);
    for (; plane < 15; plane++) {
        if (row_mask & 0x1) {
            row = 0;
            s   = src;
            d   = dest;
            for (; row < 16; row++) {
                if (plane != 3 || (column_mask & 0x1)) {
                    for (cell_index = 0; cell_index < 16; cell_index++) {
                        cell = s[row * 16 + cell_index];
                        r    = cell & 0x1F;
                        g    = (cell >> 5) & 0x1F;
                        b    = (cell >> 10) & 0x1F;
                        if (r != 0) {
                            r += red;
                            if (r <= 0) {
                                r = 1;
                            }
                            if (r >= 0x20) {
                                r = 0x1F;
                            }
                        }
                        if (g != 0) {
                            g += green;
                            if (g <= 0) {
                                g = 1;
                            }
                            if (g >= 0x20) {
                                g = 0x1F;
                            }
                        }
                        if (b != 0) {
                            b += blue;
                            if (b <= 0) {
                                b = 1;
                            }
                            if (b >= 0x20) {
                                b = 0x1F;
                            }
                        }
                        d[row * 16 + cell_index] =
                            (s[row * 16 + cell_index] & PSX_COLOR_STP_BIT) | (b << 10) | (g << 5) | r;
                    }
                }
                column_mask /= 2;
            }
        }
        row_mask /= 2;
        dest += 0x100;
        src += 0x100;
    }
    g_GfxPalettePending = 1;
}

typedef struct AreaBundleColorRecord {
    u32 header;

    union {
        s32 word;

        struct {
            u16 lo;
            u16 hi;
        } half;
    } color[2];
} AreaBundleColorRecord;

/* Latches two record fields into the bundle header color_1A pair, picking the word or halfword fields by the g_AreaSceneScriptActive mode byte. */
/* func_801583BC */
MATCH void Area_LatchBundleColors(void* obj) {
    s32 first;
    /* FAKE: pin the second field result in the retail destination register. */
    FAKE_REG(s32, second, "v1");

    if (g_AreaSceneScriptActive != 0) {
        first  = ((AreaBundleColorRecord*)obj)->color[0].half.hi;
        second = ((AreaBundleColorRecord*)obj)->color[1].half.hi;
    } else {
        first  = ((AreaBundleColorRecord*)obj)->color[0].word;
        second = ((AreaBundleColorRecord*)obj)->color[1].word;
    }
    g_AreaMapBundle.color[0] = first;
    g_AreaMapBundle.color[1] = second;
}

/* Writes one 4-byte cell record into the bundle's cell area: the u16 grid slot under (row, column) holds the record id, and the record is copied from cell+4 (cell+8 while g_AreaSceneScriptActive is zero) to the scaled slot after the 4bpp cell image. */
/* func_80158400 */
MATCH void Area_CellWriteRecord(u8* cell) {
    u32  scratch[CELL_WRITE_PAD_WORDS];
    u32* src;
    u32* dest;

    PORT(if (!GridInBounds(cell[1], cell[0], AREA_MAP_BUNDLE->width, AREA_MAP_BUNDLE->height)) return;)
    src  = (u32*)(cell + 4);
    dest = &AREA_MAP_TILES[*(AREA_MAP_GRID + cell[1] + cell[0] * AREA_MAP_BUNDLE->width)];
    if (g_AreaSceneScriptActive == 0) {
        src = (u32*)(cell + 8);
    }
    *dest = *src;
}

/* While bit 2 of g_AreaDrawFlags is set, walks the bundle record list at g_AreaMapBundle.record_list_offset (four-byte units): the opcode (low seven bits of +3) selects the handler in g_BundleRecordOpcodes and the word count at +2 advances. */
/* func_801584A4 */
MATCH void Area_BundleRunRecords(void) {
    AreaBundleRecordWord* record;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) != 0) {
        record = (AreaBundleRecordWord*)(AREA_MAP_BYTES + g_AreaMapBundle.record_list_offset * 4);
        while (record->word != 0) {
            ReturnIfZero(record->header.size);
            BreakIfOob(record->header.opcode & BUNDLE_RECORD_OPCODE_MASK, BUNDLE_RECORD_OPCODE_COUNT);
            SYS_DISPATCH_CHECKED_1(g_BundleRecordOpcodes, BUNDLE_RECORD_OPCODE_COUNT,
                                   record->header.opcode & BUNDLE_RECORD_OPCODE_MASK, (u8*)record);
            record += record->header.size;
        }
    }
}

/* The constant keeps the lui+ori codegen the original binary uses for the bank. */

/* Searches the palette records for the id g_FrameCount modulo the header word gives, copies the record's 0x20 bytes into the palette bank and raises the palette stage serial; a record id above the wanted id ends the search. */
/* func_80158550 */
MATCH void Area_AnimateClut(u8* palette_list) {
    s32*                  dest;
    s32*                  src;
    s32                   count;
    s32                   id;
    u32                   entry;
    u32                   base;
    AreaBundleRecordWord* ptr;
    PORT(AreaBundleRecordWord * end;)

    ptr = (AreaBundleRecordWord*)palette_list;
    ReturnIfZero(ptr->u16_val);
    ReturnIfOob(2, ptr->header.size);
    PORT(end = ptr + ptr->header.size;)
    id = (g_FrameCount % ptr->u16_val) + 1;
    ptr += 1;
    if ((Shl32(Area_TestCondition(ptr->s16_val), 24)) != 0) {
        base = AREA_PALETTE_WORK;
        for (;;) {
            PORT(if (ptr + 1 >= end) return;)
            ptr += 1;
            entry = ptr->word;
            if (id == (entry >> 24)) {
                ReturnIfOob((entry >> 4) & BYTE_MASK, AREA_PALETTE_ROWS);
                ReturnIfOob((entry >> 16) & BYTE_MASK, AREA_PALETTE_ROWS);
                count = 0;
                dest  = MEM_PTR(s32, (((entry >> 4) & BYTE_MASK) << 9) + (((entry & 0xF) << 5) + base));
                src   = MEM_PTR(s32, (((entry >> 16) & BYTE_MASK) << 9) + (((entry >> 7) & 0x1E0) + base));
                do {
                    *dest = *src;
                    src += 1;
                    count += 1;
                    dest += 1;
                } while (count < 8);
                g_GfxPalettePending = 1;
                return;
            }
            if (id < (s32)(entry >> 24)) {
                break;
            }
        }
    }
}

/* Draws a Gouraud-shaded quadrangle sized and coloured from the record at record when its corners fall inside the current draw area. */
/* func_8015864C */
MATCH void Area_DrawGouraudQuad(u32* record) {
    AreaBundleRecordWord* src;
    u32                   x_limit;
    u32                   y_limit;
    u32                   packed;
    s32                   tpage;
    POLY_G4*              prim;

    src = (AreaBundleRecordWord*)record;
    if (g_AreaBackdropFlags != 0) {
        src += 1;
        x_limit = (u32)(0x7FFF - g_AreaCamera.x) >> 8;
        y_limit = (0x8000 - g_AreaCamera.y) >> 8;
        packed  = src->word;
        if (((s32)x_limit >= (s32)(packed & BYTE_MASK)) && ((s32)y_limit >= (s32)((packed >> 8) & BYTE_MASK)) &&
            ((s32)((packed >> 16) & BYTE_MASK) >= (s32)x_limit) && ((s32)(packed >> 24) >= (s32)y_limit)) {
            tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
            GFX_AddDitheredDrawMode(GFX_LAYER_BACKDROP, tpage);
            prim = GFX_BeginPolyG4(0);
            setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT,
                   HOOK_VIEWPORT_RIGHT(), SCREEN_HEIGHT);
            if (g_AreaSceneScriptActive != 0) {
                src += 2;
            } else {
                src += 1;
            }
            setRGB0(prim, prim->r1 = (src->word & 0x1F) * 8, prim->g1 = (src->word >> 2) & 0xF8,
                    prim->b1 = (src->word >> 7) & 0xF8);
            setRGB2(prim, prim->r3 = (src->half.hi & 0x1F) * 8, prim->g3 = (src->word >> 18) & 0xF8,
                    prim->b3 = (src->word >> 23) & 0xF8);
            GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
        }
    }
}

/* One 8-byte move entry. */
typedef union MoveEntry {
    u32 control;

    struct {
        u16 src_xy;
        u16 flags;
    } wide;

    struct {
        u8 pad_00[MOVE_ENTRY_PAD_BYTES];
        u8 index;
        u8 y;
        u8 x;
        u8 h;
        u8 w;
    } bytes;
} MoveEntry;

/* Draws the record's selected move entry as a display rectangle and queues the primitive. */
/* func_80158830 */
MATCH void Area_QueueMoveRect(void* obj) {
    RECT       rect;
    MoveEntry* entry;
    u32        control;
    u32        dividend;
    u32        divisor;
    u32        rem;
    s16        x_part;
    u8*        base;
    u32        index;
    PORT(u8 words = ((AreaMapListHeader*)obj)->size;)

    base = obj;
    ReturnIfOob(1, words);
    if ((Shl32(Area_TestCondition(*(s16*)(base + 4)), 0x18)) != 0) {
        dividend = g_FrameCount;
        divisor  = base[0] + 1;
        rem      = dividend % divisor;
        index    = 2;
        /* The constant-true loop test and the doubled break reproduce the retail scan branch layout. */
        for (; 2 != 0; index += 2) {
            ReturnIfOob(index + 1, words);
            entry = (MoveEntry*)(base + (index << 2));
            if (entry->bytes.index >= (s32)rem) {
                if (entry->bytes.index) {
                    break;
                } else {
                    break;
                }
            }
        }
        entry  = (MoveEntry*)((index << 2) + (uptr)base);
        x_part = ((entry->wide.flags & 0xF) << 7) + SCREEN_WIDTH;
        rect.x = entry->bytes.x;
        setRECT(&rect, x_part + (rect.x >> 1), entry->bytes.y + 256, entry->bytes.w, entry->bytes.h + 1);
        control = entry->control;
        SetDrawMove(GFX_CURSOR(DR_MOVE), &rect,
                    (((entry->control >> 0xD) & 0x780) + SCREEN_WIDTH) + ((control >> 9) & 0x7F),
                    (entry->control & BYTE_MASK) | 0x100);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));
    }
}

/* One word of a rectangle list: the header, whose third byte counts the words, or a rectangle packed as x, y, width and height with a flag in bit 0. */
typedef union AreaRectWord {
    u32 rect;

    struct {
        u8 pad_00[AREA_RECT_HEADER_PAD_BYTES];
        u8 count;
        u8 pad_03;
    } header;
} AreaRectWord;

/* Marks the layer and marker bytes of every entry whose rectangle contains one of the three layer points or the base point. */
/* func_80158940 */
MATCH void Area_UpdateLayerRects(void* obj) {
    AreaRectWord* cursor = obj;
    u8*           flag;
    u8*           marker;
    s32           count;
    s32           i;
    s32           j;
    u8            x;
    u8            y;
    u8            width;
    u8            height;
    s32           point_x;
    s32           point_y;

    if (g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) {
        return;
    }
    count = cursor->header.count - 1;
    cursor++;
    for (i = 0; i < count; i++) {
        j      = 0;
        flag   = &g_Game.members[0].draw_layer;
        marker = &g_Game.members[0].status.stat_multipliers[0];
        x      = cursor->rect >> 24;
        y      = cursor->rect >> 16;
        width  = (cursor->rect >> 9) & 0x7F;
        height = (cursor->rect >> 2) & 0x7F;
        for (; j < PARTY_SLOT_COUNT; flag += sizeof(PartyMember), marker += sizeof(PartyMember), j++) {
            point_x = g_Game.members[j].pos.x.fixed + COORD_HALF;
            point_y = g_Game.members[j].pos.y.fixed + COORD_HALF;
            if (FIX_INT(point_x) >= x && FIX_INT(point_x) < width + x && FIX_INT(point_y) >= y &&
                FIX_INT(point_y) < height + y) {
                if (cursor->rect & 1) {
                    *marker |= 1;
                    *flag = 4;
                } else {
                    *marker &= 0xFE;
                    *flag = g_AreaDrawMode;
                }
            }
        }
        point_x = g_Game.indicator.pos.x.fixed + COORD_HALF;
        point_y = g_Game.indicator.pos.y.fixed + COORD_HALF;
        if (FIX_INT(point_x) >= x && FIX_INT(point_x) < width + x && FIX_INT(point_y) >= y &&
            FIX_INT(point_y) < height + y) {
            if (cursor->rect & 1) {
                g_Game.indicator.param.value |= 1;
            } else {
                g_Game.indicator.param.value &= 0xFE;
            }
        }
        cursor++;
    }
}

/* func_80158B24 */
MATCH void Area_CellIndex(void) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    s16* table_base;
    s16* value;
    s16* cell;
    u8*  record;
    u8*  table;
    s32  origin_x;
    s32  origin_y;
    s32  row_offset;
    s32  column_offset;
    s32  row;
    s32  column;
    s32  dy;
    uptr base;
    u16  record_index;
    PORT(s32 record_bytes;)

    table_base = (s16*)&g_AreaCellGrid;
    for (row = 0; row < AREA_CELL_GRID_ROWS; row++) {
        column = AREA_CELL_GRID_COLS - 1;
        value  = table_base + row * AREA_CELL_GRID_COLS + AREA_CELL_GRID_COLS - 1;
        do {
            *value = 0;
            column--;
            value -= PORT_EXPR(1, column >= 0);
        } while (column >= 0);
    }

    PORT(record_bytes = g_AreaMapBundle.cell_record_offset * 4;)
    record = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4;
    if (Port_ReadLE32(record) != 0) {
        table         = (u8*)&g_AreaCellGrid;
        origin_x      = g_AreaMap.tile_origin_x;
        origin_y      = g_AreaMap.tile_origin_y;
        row_offset    = g_AreaMap.grid_row;
        column_offset = g_AreaMap.grid_column;
        do {
            /* FAKE: Reuse v1 for the x delta, difference and adjusted column. */
            FAKE_REG(s32, difference, "v1");
            s32 raw_row;
            difference = ((AreaMapCellHeader*)record)->x_01 - origin_x;
            dy         = ((AreaMapCellHeader*)record)->y_00 - origin_y;
            raw_row    = difference + dy;
            difference = difference - dy;
            if (((u32)raw_row < AREA_CELL_GRID_ROWS) && ((u32)difference < AREA_CELL_GRID_ROWS)) {
                {
                    s32 row_delta;
                    /* FAKE: Pin wrapped row to a0. */
                    FAKE_REG(s32, table_row, "a0");
                    row_delta = raw_row + 1;
                    raw_row   = row_offset + row_delta;
                    if (raw_row < AREA_CELL_GRID_ROWS) {
                        table_row = raw_row;
                    } else {
                        table_row = raw_row - AREA_CELL_GRID_ROWS;
                    }
                    raw_row = table_row;
                }
                /* FAKE: Preserve row scheduling. */
                FAKE_BARRIER();
                {
                    /* FAKE: Pin column step to v0 for the retail calculation. */
                    FAKE_REG(s32, column_delta, "v0");
                    /* FAKE: Pin wrapped column to a0 after row use ends. */
                    FAKE_REG(s32, table_column, "a0");
                    column_delta = difference / 2 + 1;
                    difference   = column_offset + column_delta;
                    if (difference < AREA_CELL_GRID_COLS) {
                        table_column = difference;
                    } else {
                        table_column = difference - AREA_CELL_GRID_COLS;
                    }
                    ReturnIfOob(raw_row, AREA_CELL_GRID_ROWS);
                    ReturnIfOob(table_column, AREA_CELL_GRID_COLS);
                    difference = PORT_EXPR(-(sptr)AREA_MAP_BYTES, 0);
                    base       = raw_row * 0x38 + (uptr)table;
                    cell       = (s16*)((table_column * 2) + base);
                    /* FAKE: Preserve wrapped-index order. */
                    FAKE_BARRIER();
                    record_index = g_AreaMapBundle.cell_record_offset;
                    difference += PORT_EXPR((sptr)record, record_bytes);
                    difference -= record_index * 4;
                    difference = (difference >> 2) + 1;
                    *cell      = difference;
                }
            }
            ReturnIfZero(((AreaMapCellHeader*)record)->words_02);
            PORT(record_bytes += ((AreaMapCellHeader*)record)->words_02 * 4;)
            ReturnIfOob(record_bytes, (HALF_MASK + 1) * 4);
            record += ((AreaMapCellHeader*)record)->words_02 * 4;
        } while (Port_ReadLE32(record) != 0);
    }
}
