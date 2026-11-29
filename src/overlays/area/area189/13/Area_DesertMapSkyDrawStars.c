#include "area189_13.h"

/* Draws the rain sheet: three placed tiles and a three-tile column stepping down the screen. */
/* func_801F43E8 */
MATCH void Area_DesertMapSkyDrawStars(s32 scale) {
    TILE_1* tile;
    s16     cell_y;
    s32     x;
    s16     y;
    s32     tile_y;
    s32     cy;
    s32     dx;
    s32     dy;
    u32     angle;
    s32     step;
    s32     i;

    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), 0);
    func_801F497C(sizeof(TILE_1));
    tile = (TILE_1*)g_GfxPrimCursor;
    SetTile1(tile);
    SetSemiTrans(tile, 1);
    tile->x0 = (((g_AreaCameraAngle.vz + 0x200) & 0xFFFu) * 5) >> 4;
    tile->y0 = 0x2D;
    tile->r0 = ((scale << 8) - scale) / 128;
    tile->g0 = (rand() & 0x7F) * scale / 128;
    tile->b0 = (rand() & 0x7F) * scale / 128;
    func_801F497C(sizeof(TILE_1));
    Area_DesertMapSkyDrawTwinkle(tile);

    cell_y   = g_AreaTargetCellY;
    tile     = (TILE_1*)g_GfxPrimCursor;
    y        = cell_y / 85 - 1;
    tile->y0 = y;
    if ((u16)y < 0x5A) {
        SetTile1(tile);
        SetSemiTrans(tile, 1);
        tile->x0 = (((g_AreaCameraAngle.vz + 0x400) & 0xFFFu) * 5) >> 4;
        tile->r0 = ((scale << 8) - scale) / 128;
        tile->g0 = (rand() & 0x7F) * scale / 128;
        tile->b0 = (rand() & 0x7F) * scale / 128;
        func_801F497C(sizeof(TILE_1));
        Area_DesertMapSkyDrawTwinkle(tile);
    }

    dy = 0x1400;
    dy -= g_AreaTargetCellY;
    dy   = abs(dy);
    tile = (TILE_1*)g_GfxPrimCursor;
    y    = dy * dy / 98304;
    if ((g_AreaTargetCellX >> 8) >= 0xF) {
        y = (g_AreaTargetCellX - 0xF00) / 25 + (s16)(y + 8);
    } else {
        y = y + 8;
    }
    tile->y0 = y;
    if ((u16)y < 0x5A) {
        SetTile1(tile);
        SetSemiTrans(tile, 1);
        tile->x0 = (((g_AreaCameraAngle.vz - 0x200) * 5) >> 4) + (g_AreaTargetCellY - 0x1480) / 17;
        tile->r0 = ((rand() + 0x80) & 0xFF) * scale / 128;
        tile->g0 = ((rand() + 0x80) & 0xFF) * scale / 128;
        tile->b0 = ((rand() + 0x80) & 0xFF) * scale / 128;
        func_801F497C(sizeof(TILE_1));
        Area_DesertMapSkyDrawTwinkle(tile);
    }

    dx = abs(g_AreaTargetCellX - 0x1480);
    dy = abs(g_AreaTargetCellY - 0x1380);
    dx = dx > 0x900 ? 0x900 : dx;
    dy = dy > 0x400 ? 0x400 : dy;
    dx = (0xD00 - (dx + dy)) / 43 + 0x14;
    dx = dx < 0x28 ? 0x28 : dx;
    x  = g_AreaTargetCellX;
    if (x < 0xB00) {
        x = 0xB00;
    }
    x  = x > 0x1E00 ? 0x1E00 : x;
    cy = g_AreaTargetCellY;
    if (cy < 0xF00) {
        cy = 0xF00;
    }
    cy = cy > 0x1800 ? 0x1800 : cy;
    for (i = 0, step = 0, tile_y = dx; i < 3; i++) {
        tile     = (TILE_1*)g_GfxPrimCursor;
        tile->y0 = tile_y;
        if ((s16)tile_y < 0x5A) {
            SetTile1(tile);
            SetSemiTrans(tile, 1);
            angle    = g_AreaCameraAngle.vz + ratan2(cy - 0x1380, x - 0x1480) + 0x633;
            tile->x0 = ((angle & 0xFFF) * 5 >> 4) - step;
            tile->r0 = (rand() & 0x7F) * scale / 128;
            tile->g0 = (rand() & 0x7F) * scale / 128;
            tile->b0 = ((scale << 8) - scale) / 128;
            func_801F497C(sizeof(TILE_1));
        }
        step += 0xA;
        tile_y += 8;
    }
}
