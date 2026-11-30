/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area016_13.h"

/* Holds the text stream's offset in the 0x80010000 block. */

/* Local view: this caller passes s16 arguments; the s32 definition only
 * changes the callee prologue save order. */

MATCH void func_801F40C4(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_APPEND_ACTOR_PRIMITIVES | AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x, y, 4);
    ((void (*)(s16, s16, u32))Area_DrawHUDSprite)(x + 0x80, y, 5);
    UI_TextDraw(x + 4, y + 4, 0, TEXT_LENGTH_MAX, (u8*)(D_80010008 + 0x80010000u));
}

/* func_801F4178 */
MATCH void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeRoutines, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SpawnFlock.h"

#include "overlays/area/shared/Actor_StartFlying.h"

#include "overlays/area/shared/Actor_Fly.h"

/* func_801F45CC */
MATCH void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaMode2Routines, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

MATCH void func_801F4610(void) {
    s32 row;
    s32 map_offset;

    if (g_Characters[CHAR_INDEX_RYU].character_id == CHAR_ID_RYU_PAJAMAS || (g_ScenarioState.flags_01 & 0x1)) {
        Actor_Clear();
        return;
    }
    WorldMap_FindRegion();
    Area_SceneSelectRecord(0x205);

    SELF(Actor)->unk_48       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();

    row                                                 = SELF(Actor)->param.unk_0B;
    map_offset                                          = D_801F4DA0[row].y * g_AreaMapBundle.width;
    *(g_AreaCellCodes + map_offset + D_801F4DA0[row].x) = 0xA0;
    Script_Select(0);
    SELF(Actor)->header.mode = 1;
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.h"

#include "overlays/area/shared/world_cloud.h"

/* FAKE: the vertex stores cast to s16 inline to keep retail's add order. CLEANUP: name the vertex fields. */
MATCH void func_801F4768(void) {
    POLY_FT4* prim;
    POLY_FT4* cell;
    SVECTOR*  quad;
    SVECTOR*  q1;
    SVECTOR*  q2;
    SVECTOR*  q3;
    long      depth;
    long      flag;
    s32       width;
    s32       size;
    s32       row;
    s32       col;
    s32       x_high;
    s32       y_high;

    if (SELF(Actor)->header.step == 0) {
        COORD_INT(SELF(Actor)->pos.y) += g_FrameCount & 0xF;
        SELF(Actor)->header.step++;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }

    width = SELF(Actor)->param.cloud_layer - 2;
    SELF(Actor)->pos.y.fixed += 0x800 + (width << 10);
    if (g_AreaMapBundle.height + 8 < COORD_INT(SELF(Actor)->pos.y)) {
        COORD_INT(SELF(Actor)->pos.y) = -8;
    }

    if (abs(g_AreaCamera.scroll_x.part.integer - COORD_INT(SELF(Actor)->pos.x)) >= 0x1A && abs(g_AreaCamera.scroll_y.part.integer - COORD_INT(SELF(Actor)->pos.y)) >= 0x1A) {
        return;
    }

    prim = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    quad     = g_ScratchPadVectors;
    q1       = quad + 1;
    q2       = quad + 2;
    q3       = quad + 3;
    size     = ((2 - width) << 8) + abs(0xF - (g_FrameCount & 0x1F));
    x_high   = (SELF(Actor)->pos.x.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    y_high   = (SELF(Actor)->pos.y.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    quad->vz = WORLD_CLOUD_DEPTH;
    q1->vz   = WORLD_CLOUD_DEPTH;
    q2->vz   = WORLD_CLOUD_DEPTH;
    q3->vz   = WORLD_CLOUD_DEPTH;
    quad->vx = x_high - size;
    quad->vy = y_high - size;
    q1->vx   = x_high + size;
    q1->vy   = y_high - size;
    q2->vx   = x_high - size;
    q2->vy   = y_high + size;
    q3->vx   = x_high + size;
    q3->vy   = y_high + size;
    RotTransPers4(quad, q1, q2, q3, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(width | WORLD_CLOUD_DIM_PART_WORD, prim, 1);
    GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

    for (row = 0; row < (2 - width) * 4 + 1; row++) {
        for (col = 0; col < (2 - width) * 4; col++) {
            cell = Area_CellFindQuad(COORD_INT(SELF(Actor)->pos.x) - (2 - width) + col, COORD_INT(SELF(Actor)->pos.y) - (2 - width) + row);
            if (cell == NULL) {
                continue;
            }
            prim = (POLY_FT4*)g_GfxPrimCursor;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            PSX_SET_SEMI_TRANSPARENT(prim);
            *(u32*)&prim->x0 = *(u32*)&cell->x0;
            *(u32*)&prim->x1 = *(u32*)&cell->x1;
            *(u32*)&prim->x2 = *(u32*)&cell->x2;
            *(u32*)&prim->x3 = *(u32*)&cell->x3;
            prim->clut       = getClut(176, 483);
            prim->tpage      = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 704, 256);
            setRGB0(prim, 40, 40, 40);
            setUV4(prim, D_801F51D8[width] + col * D_801F51E0[width], D_801F51DC[width] + row * D_801F51E0[width] - D_801F51E0[width] * COORD_FRAC(SELF(Actor)->pos.y) / 0x10000,
                   D_801F51E0[width] + (D_801F51D8[width] + D_801F51E0[width] * col), D_801F51DC[width] + row * D_801F51E0[width] - D_801F51E0[width] * COORD_FRAC(SELF(Actor)->pos.y) / 0x10000,
                   D_801F51D8[width] + col * D_801F51E0[width], D_801F51E0[width] + (u8)(D_801F51DC[width] + row * D_801F51E0[width] - D_801F51E0[width] * COORD_FRAC(SELF(Actor)->pos.y) / 0x10000),
                   D_801F51E0[width] + (D_801F51D8[width] + D_801F51E0[width] * col),
                   D_801F51E0[width] + (u8)(D_801F51DC[width] + row * D_801F51E0[width] - D_801F51E0[width] * COORD_FRAC(SELF(Actor)->pos.y) / 0x10000));
            Area_CellAddPrim(TO_COORD(COORD_INT(SELF(Actor)->pos.x) - (2 - width) + col), TO_COORD(COORD_INT(SELF(Actor)->pos.y) - (2 - width) + row), 1, 0x28);
        }
    }
}
