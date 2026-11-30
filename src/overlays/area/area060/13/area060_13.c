/* area060: one source file; the bytes show no boundary inside this image. */
#include "area060_13.h"

/* func_801F2C04 */
MATCH s32 Area_RunStep(void) {
    SYS_DISPATCH_BYTE(D_801F3330, SELF(Actor)->header.step);
}

MATCH void func_801F2C48(void) {
    g_AreaCameraAngle.vx = -0x340;
    SetGeomOffset(0xA0, 0x90);
    SELF(Actor)->header.step += 1;
}

/* Column `col` of the map bundle's per-cell shade words; index it by a row's first cell. */
#define CELL_COLUMN(col)       (MEM_PTR(u32, MAP_BUNDLE_BASE + AREA_MAP_BUNDLE_SIZE) + (col))
/* One cell's shade word: `high` in its two upper bytes and `low` in its two lower ones. */
#define CELL_SHADES(high, low) (((high) << 24) | ((high) << 16) | ((low) << 8) | (low))

/* The map reveal: the scrolling backdrop, the shade band and the cell rows around the target. */
MATCH void func_801F2C90(void) {
    POLY_FT4* poly;
    POLY_G4*  quads;
    POLY_G4*  quad;
    RECT*     rect;
    u16*      x_stops;
    u16*      x_next;
    u8        phase;
    s32       i;
    s32       band_offset;
    s32       x;
    s32       col;
    s32       width;
    s32       y;

    rect = (RECT*)g_GfxPrimCursor;
    g_GfxPrimCursor += sizeof(RECT);
    rect->x = 0xE0;
    rect->y = 0;
    rect->w = rect->h = 0x20;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x225 : 0x95, rect);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    poly = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(poly);
    SetShadeTex(poly, 1);
    setXY4(poly, 0, 0x38, 0x140, 0x38, 0, 0x58, 0x140, 0x58);
    setUV4(poly, 0, 0, 0xFF, 0, 0, 0x40, 0xFF, 0x40);
    poly->tpage = (GetGraphType() == 1 || GetGraphType() == 2) ? 0x225 : 0x95;
    poly->clut  = getClut(0, 484);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));

    rect = (RECT*)g_GfxPrimCursor;
    g_GfxPrimCursor += sizeof(RECT);
    rect->x = 0;
    rect->y = 0;
    rect->w = rect->h = 0x100;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x225 : 0x95, rect);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    for (i = 0; i < 3; i++) {
        poly = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(poly);
        SetShadeTex(poly, 1);
        phase       = g_FrameCount >> 3;
        x           = phase + (i - 1) * 0x100;
        poly->y0    = 0;
        poly->y1    = 0;
        poly->y2    = 0x40;
        poly->y3    = 0x40;
        poly->u0    = 0;
        poly->v0    = 0;
        poly->u1    = 0xFF;
        poly->v1    = 0;
        poly->u2    = 0;
        poly->v2    = 0x40;
        poly->u3    = 0xFF;
        poly->v3    = 0x40;
        poly->x0    = x;
        poly->x1    = x + 0x100;
        poly->x2    = x;
        poly->x3    = x + 0x100;
        poly->tpage = (GetGraphType() == 1 || GetGraphType() == 2) ? 0x229 : 0x99;
        poly->clut  = getClut(0, 486);
        func_801F3288(sizeof(POLY_FT4));
    }

    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x2A5 : 0xB5, 0);
    func_801F3288(sizeof(DR_MODE));

    /* The step table's payload: the band's x stops at +8 and its top and bottom rows at +0x14. */
    x_stops     = (u16*)(D_801F3330 + 8);
    band_offset = -((g_AreaScrollTargetX - 0x2D0000) >> 15);
    x_next      = x_stops + 1;
    quads       = (POLY_G4*)g_GfxPrimCursor;
    for (i = 0; i < 4; i++) {
        quad = &quads[i];
        SetPolyG4(quad);
        SetSemiTrans(quad, 1);
        setXY4(quad, x_stops[i], 0x40, x_next[i], 0x40, x_stops[i], D_801F3330[0x14 + i] + band_offset, x_next[i], D_801F3330[0x15 + i] + band_offset);
        setRGB0(quad, 0xFF, 0xFF, 0xFF);
        setRGB1(quad, 0xFF, 0xFF, 0xFF);
        setRGB2(quad, 0, 0, 0);
        setRGB3(quad, 0, 0, 0);
        func_801F3288(sizeof(POLY_G4));
    }

    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x2A5 : 0xB5, 0);
    func_801F3288(sizeof(DR_MODE));

    for (i = 0; i < 10; i++) {
        s32 row = i + 4;

        y = g_AreaScrollTargetCoordY.part.integer;
        for (col = 0x2D; col < 0x31; col++) {
            width                               = AREA_MAP_BUNDLE->width;
            CELL_COLUMN(col)[(y + 3) * width]   = CELL_SHADES(0x20, 0x20);
            CELL_COLUMN(col)[(y + row) * width] = CELL_SHADES(((i + 1) / 2) + 0x20, (i / 2) + 0x20);
        }
    }
    for (i = 0; i < 14; i++) {
        s32 row = i + 4;

        y = g_AreaScrollTargetCoordY.part.integer;
        for (col = 0x2D; col < 0x31; col++) {
            width                               = AREA_MAP_BUNDLE->width;
            CELL_COLUMN(col)[(y - 3) * width]   = CELL_SHADES(0x20, 0x20);
            CELL_COLUMN(col)[(y - row) * width] = CELL_SHADES((i / 2) + 0x20, ((i + 1) / 2) + 0x20);
        }
    }
}

MATCH void func_801F3288(u8 size) {
    u8* prim;

    prim = g_GfxPrimCursor;
    if ((u8*)(g_GfxBufferIndex * 0x9000 + PRIM_ARENA_BASE) > (prim + size)) {
        g_GfxPrimCursor = prim + size;
        setaddr(D_80142F94[g_GfxBufferIndex + 4][0], prim);
        D_80142F94[g_GfxBufferIndex + 4][0] = (u32*)prim;
    }
}

MATCH void func_801F3310(void) {
    g_GameFlags |= 0x2000;
}
