/* area060: one source file; the bytes show no boundary inside this image. */
#include "area060_13.h"

static void Area_ReservePrimBytes(u8 size);

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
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

    rect = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    rect->x = 0xE0;
    rect->y = 0;
    rect->w = rect->h = 0x20;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), rect);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    SetShadeTex(poly, 1);
    setXY4(poly, 0, 0x38, 0x140, 0x38, 0, 0x58, 0x140, 0x58);
    setUV4(poly, 0, 0, 0xFF, 0, 0, 0x40, 0xFF, 0x40);
    poly->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    poly->clut  = getClut(0, 484);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));

    rect = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    rect->x = 0;
    rect->y = 0;
    rect->w = rect->h = 0x100;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), rect);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    for (i = 0; i < 3; i++) {
        poly = GFX_CURSOR(POLY_FT4);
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
        poly->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256);
        poly->clut  = getClut(0, 486);
        Area_ReservePrimBytes(sizeof(POLY_FT4));
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_ReservePrimBytes(sizeof(DR_MODE));

    /* The step table's payload: the band's x stops at +8 and its top and bottom rows at +0x14. */
    x_stops     = (u16*)(D_801F3330 + 8);
    band_offset = -((g_AreaScrollTargetX - 0x2D0000) >> 15);
    x_next      = x_stops + 1;
    quads       = GFX_CURSOR(POLY_G4);
    for (i = 0; i < 4; i++) {
        quad = &quads[i];
        SetPolyG4(quad);
        PSX_SET_SEMI_TRANSPARENT(quad);
        setXY4(quad, x_stops[i], 0x40, x_next[i], 0x40, x_stops[i], D_801F3330[0x14 + i] + band_offset, x_next[i], D_801F3330[0x15 + i] + band_offset);
        setRGB0(quad, 0xFF, 0xFF, 0xFF);
        setRGB1(quad, 0xFF, 0xFF, 0xFF);
        setRGB2(quad, 0, 0, 0);
        setRGB3(quad, 0, 0, 0);
        Area_ReservePrimBytes(sizeof(POLY_G4));
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_ReservePrimBytes(sizeof(DR_MODE));

    for (i = 0; i < 10; i++) {
        s32 row = i + 4;

        y = COORD_INT(g_AreaScrollTargetCoordY);
        for (col = 0x2D; col < 0x31; col++) {
            width                               = AREA_MAP_BUNDLE->width;
            CELL_COLUMN(col)[(y + 3) * width]   = CELL_SHADES(0x20, 0x20);
            CELL_COLUMN(col)[(y + row) * width] = CELL_SHADES(((i + 1) / 2) + 0x20, (i / 2) + 0x20);
        }
    }
    for (i = 0; i < 14; i++) {
        s32 row = i + 4;

        y = COORD_INT(g_AreaScrollTargetCoordY);
        for (col = 0x2D; col < 0x31; col++) {
            width                               = AREA_MAP_BUNDLE->width;
            CELL_COLUMN(col)[(y - 3) * width]   = CELL_SHADES(0x20, 0x20);
            CELL_COLUMN(col)[(y - row) * width] = CELL_SHADES((i / 2) + 0x20, ((i + 1) / 2) + 0x20);
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ReservePrimBytes.inc.c"

MATCH static void func_801F3310(void) {
    g_GameFlags |= 0x2000;
}
