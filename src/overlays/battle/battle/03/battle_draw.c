/* The battle drawing primitives: numbers, tiles, gauges and lines. */
#define Battle_DrawFadeTile  func_801D99AC_decl_guard
#define Battle_DrawTile      func_801D9DBC_decl_guard
#define Battle_DrawStatLabel func_801DA078_decl_guard
#include "battle_03.h"
#undef Battle_DrawFadeTile
#undef Battle_DrawTile
#undef Battle_DrawStatLabel

/* func_801D94D4 */
MATCH void Battle_DrawSmallNumber(s32 x, u32 y, s32 clut_index, s32 text_value) {
    u8    index;
    u8    glyph;
    u8    digit;
    SPRT* packet;
    u16   clut;

    index = 0;
    if ((u16)text_value == 0xFFFFu) {
        TEXT_FormatLiteral(g_UITextFormatBuffer, D_801D0C70);
    } else {
        TEXT_Format(g_UITextFormatBuffer, D_801D0C74, (u16)text_value);
    }
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    do {
        glyph = g_UITextFormatBuffer[index];
        if (glyph != ' ') {
            g_UITextFormatBuffer[index] = glyph - '0';
            packet                      = (SPRT*)g_GfxPrimCursor;
            clut                        = GetClut((clut_index & BYTE_MASK) << 4, STAGE_PALETTE_Y);
            packet->clut                = clut;
            setRGB0(packet, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            setXY0(packet, x, y);
            digit      = g_UITextFormatBuffer[index];
            packet->v0 = 216;
            setWH(packet, 6, 5);
            packet->u0 = digit * 6u - 80u;
            SetSprt(packet);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
        }

        x += 5;
    } while (g_UITextFormatBuffer[++index] != 0);
}

/* renders the formatted capture count as a row of digit sprites,
 * advancing eight pixels per glyph and skipping blanks.
 */
/* func_801D9684 */
MATCH void Battle_DrawNumber(s16 x, s16 y, u8 palette, u16 value) {
    u8    i;
    SPRT* prim;

    i = 0;
    TEXT_Format(g_UITextFormatBuffer, D_801D0C78, value);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    do {
        if (g_UITextFormatBuffer[i] != ' ') {
            g_UITextFormatBuffer[i] -= '0';
            prim = (SPRT*)g_GfxPrimCursor;
            setClut(prim, palette * 16, STAGE_PALETTE_Y);
            setRGB0(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
            setXY0(prim, x, y);
            setUV0(prim, (g_UITextFormatBuffer[i] * 8) - 80, 208);
            setWH(prim, 8, 8);
            SetSprt(prim);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
        }
        x += 8;
    } while (g_UITextFormatBuffer[++i] != 0);
}

/* func_801D9804 */
MATCH void Battle_DrawDamageLabel(s32 x, s32 y, s32 palette, s32 label) {
    SPRT* packet;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    packet       = (SPRT*)g_GfxPrimCursor;
    clut         = GetClut((palette & BYTE_MASK) << 4, STAGE_PALETTE_Y);
    packet->clut = clut;
    setRGB0(packet, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setUV0(packet, ((label & BYTE_MASK) * 24 + 104), 208);
    setXY0(packet, x, y);
    setWH(packet, 24, 8);
    SetSprt(packet);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D9900 */
MATCH void Battle_DrawDimOverlay(void) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    setWH(tile, 960, SCREEN_HEIGHT);
    setXY0(tile, 0, 0);
    setRGB0(tile, 40, 40, 40);
    SetSemiTrans(tile, 1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801D99AC */
MATCH void Battle_DrawFadeTile(s16 x, s16 y, u8 size_index) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    setXY0(tile, x, y);
    *(u16*)&tile->w = D_801EAE50[size_index * 2];
    *(u16*)&tile->h = D_801EAE52[size_index * 2];
    setRGB0(tile, g_ScratchPad.cells.bytes[0], g_ScratchPad.cells.bytes[1], g_ScratchPad.cells.bytes[2]);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

MATCH void Battle_DrawPanelShape(s16 x, s16 y, s32 shape_index, s32 shade) {
    POLY_F4* prim;
    s8*      selector;

    prim = (POLY_F4*)g_GfxPrimCursor;
    SetPolyF4(prim);
    shape_index = (shape_index & BYTE_MASK) * 0x10;
    setXY4(prim, x + *(s16*)((u8*)&D_801EAD30 + shape_index), y + *(s16*)((u8*)&D_801EAD30 + shape_index + 2), x + *(s16*)((u8*)&D_801EAD30 + shape_index + 4),
           y + *(s16*)((u8*)&D_801EAD30 + shape_index + 6), x + *(s16*)((u8*)&D_801EAD30 + shape_index + 8), y + *(s16*)((u8*)&D_801EAD30 + shape_index + 0xA),
           x + *(s16*)((u8*)&D_801EAD30 + shape_index + 0xC), y + *(s16*)((u8*)&D_801EAD30 + shape_index + 0xE));
    shade &= BYTE_MASK;
    selector = &g_WindowStyle;
    /* A halfword read: the palette entry's low five bits are one channel. */
    setRGB0(prim, PSX_COLOR_R(*(volatile u16*)(MEM_PTR(u8, 0x80033A08u) + (((*selector * 2) + shade) << 5))) << 3,
            PSX_COLOR_G(*(volatile u16*)(MEM_PTR(u8, 0x80033A08u) + (((*selector * 2) + shade) << 5))) << 3,
            PSX_COLOR_B(*(volatile u16*)(MEM_PTR(u8, 0x80033A08u) + (((*selector * 2) + shade) << 5))) << 3);
    SetSemiTrans(prim, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
}

/* func_801D9C80 */
MATCH void Battle_DrawWindowTile(s16 x, s16 y, u8 template_index, u8 shade) {
    TILE* tile;
    s8*   selector;

    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    setXY0(tile, x, y);
    setWH(tile, D_801EAE50[template_index * 2], D_801EAE52[template_index * 2]);
    selector = &g_WindowStyle;
    setRGB0(tile, PSX_COLOR_R(*(volatile u16*)(MEM_PTR(u8, 0x80033A08u) + ((*selector * 2 + shade) << 5))) << 3,
            PSX_COLOR_G(*(volatile u16*)(MEM_PTR(u8, 0x80033A08u) + ((*selector * 2 + shade) << 5))) << 3,
            PSX_COLOR_B(*(volatile u16*)(MEM_PTR(u8, 0x80033A08u) + ((*selector * 2 + shade) << 5))) << 3);
    SetSemiTrans(tile, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801D9DBC */
MATCH void Battle_DrawTile(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans) {
    TILE* tile;
    u16   color;
    u16   height;

    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    setXY0(tile, x, y);
    tile->w = D_801EAE50[template_index * 2];
    color   = packed_color;
    height  = D_801EAE52[template_index * 2];
    setRGB0(tile, (color >> 7) & 0xF8, (color >> 2) & 0xF8, PSX_COLOR_R(packed_color) * 8);
    tile->h = height;
    SetSemiTrans(tile, semi_trans);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Draws a battle gauge bar 7 high: the body stretched over its width, lit or dim by the flag, then its end cap. */
/* func_801D9E9C */
MATCH void Battle_DrawGaugeBar(s32 x, s32 y, s32 width, s32 cap_width, u8 variant) {
    POLY_FT4* poly;
    s32       flag;

    poly = (POLY_FT4*)g_GfxPrimCursor;
    flag = variant;
    SetPolyFT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    if (flag == 0) {
        poly->clut = GetClut(0xE0, STAGE_PALETTE_Y);
    } else {
        poly->clut = GetClut(0xB0, STAGE_PALETTE_Y);
    }
    setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setXYWH(poly, x, y, width & BYTE_MASK, 7);
    if (flag == 0) {
        setUVWH(poly, 0x90, 0xD8, 7, 7);
    } else {
        setUVWH(poly, 0x80, 0xD8, 7, 7);
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));

    poly = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    poly->clut  = GetClut(0xB0, STAGE_PALETTE_Y);
    setRGB0(poly, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setXYWH(poly, x + (width & BYTE_MASK), y, (u8)cap_width, 7);
    setUVWH(poly, 0x98, 0xD8, 7, 7);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* NOTE: measurement guard only. Landing needs
 * `void Battle_DrawStatLabel(s32 x, s32 y, s32 label);` in battle_03.h:312
 * and this guard removed. */
/* func_801DA078 */
MATCH void Battle_DrawStatLabel(s32 x, s32 y, s32 label) {
    SPRT* sprite;
    s32   texture_u;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    texture_u = (label & BYTE_MASK) << 4;
    sprite    = (SPRT*)g_GfxPrimCursor;
    setWH(sprite, 16, 8);
    sprite->clut = STAGE_PALETTE_CLUT;
    setRGB0(sprite, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    sprite->v0 = 216;
    sprite->u0 = texture_u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* Queues a 4x4 tile sprite at the origin, textured from the tile table and tinted by the palette row. */
/* func_801DA14C */
MATCH void Battle_DrawTileSprite(s32 origin_x, s32 origin_y, s32 tile_offset, s32 clut_index) {
    s32       x;
    s32       y;
    s16       start_y;
    s16       start_x;
    s32       v_delta;
    s32       palette_offset;
    s32       palette_index;
    POLY_FT4* primitive;

    primitive      = (POLY_FT4*)g_GfxPrimCursor;
    x              = origin_x;
    y              = origin_y;
    palette_offset = tile_offset;
    palette_index  = clut_index;
    SetPolyFT4(primitive);
    /* FAKE: the volatile typed store keeps tpage ahead of the palette load. */
    *(volatile u16*)&primitive->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    palette_index &= BYTE_MASK;
    /* FAKE: retail reads g_WindowStyle as s8. */
    setClut(primitive, (((*(s8*)&g_WindowStyle) * 2) + palette_index) * 16, STAGE_PALETTE_Y + 1);
    start_x = x;
    setRGB0(primitive, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    start_y = y;
    x += 4;
    y += 4;
    palette_offset &= BYTE_MASK;
    palette_offset *= 4;
    setXY4(primitive, start_x, start_y, x, start_y, start_x, y, x, y);
    v_delta = palette_index * 8;
    setUV0(primitive, D_801EAF2C[palette_offset], (D_801EAF2D[palette_offset] - v_delta));
    primitive->u1 = (D_801EAF2C[palette_offset] + D_801EAF2E[palette_offset]);
    primitive->v1 = (D_801EAF2D[palette_offset] - v_delta);
    primitive->u2 = D_801EAF2C[palette_offset];
    primitive->v2 = (D_801EAF2F[palette_offset] + (D_801EAF2D[palette_offset] - v_delta));
    primitive->u3 = (D_801EAF2C[palette_offset] + D_801EAF2E[palette_offset]);
    primitive->v3 = (D_801EAF2F[palette_offset] + (D_801EAF2D[palette_offset] - v_delta));
    SetSemiTrans(primitive, palette_index);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

MATCH void func_801DA328(s16 x, s16 y, u8 u, u8 v, u8 clut_x) {
    SPRT* sprite;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    clut = clut_x;
    clut &= 0x3F;
    sprite = (SPRT*)g_GfxPrimCursor;
    setWH(sprite, 8, 8);
    sprite->clut = 0x7800 | clut;
    setRGB0(sprite, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    sprite->v0 = v;
    sprite->u0 = u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801DA408 */
MATCH void Battle_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* primitive;

    primitive = (LINE_F2*)BATTLE_GLOBAL_WORD_598C;
    SetLineF2(primitive);
    setRGB0(primitive, r, g, b);
    setXY2(primitive, x0, y0, x1, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA4B4 */
MATCH void Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* primitive;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    primitive = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(primitive);
    setRGB0(primitive, r, g, b);
    setXY0(primitive, x0, y0);
    primitive->x1 = x1;
    primitive->y1 = y1;
    PSX_SET_SEMI_TRANSPARENT(primitive);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

MATCH void Battle_DrawPanelLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* primitive;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    primitive = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(primitive);
    setRGB0(primitive, r, g, b);
    setXY0(primitive, x0, y0);
    primitive->x1 = x1;
    primitive->y1 = y1;
    SetSemiTrans(primitive, 1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

MATCH u8 func_801DA69C(u32 enemy_index) {
    s8 owner_index;
    s8 scan_index;
    u8 slot_type;

    enemy_index &= BYTE_MASK;
    slot_type   = g_BattleEnemyBattlers[enemy_index].enemy_id.byte.type;
    owner_index = 7;
    while (owner_index >= 0) {
        if (D_8014833A[owner_index + 5].type == enemy_index + 3u) {
            break;
        }
        owner_index -= 1;
    }

    for (scan_index = 7; scan_index > owner_index; scan_index--) {
        u8 ui_mode;
        u8 ui_type;

        ui_mode = g_UIPanelTasks[scan_index + 5].state;
        if (ui_mode == 2u) {
            continue;
        }
        if (ui_mode == 3u) {
            continue;
        }
        ui_type = D_8014833A[scan_index + 5].type;
        if (ENEMY_COMBATANT(ui_type).enemy_id.byte.type == slot_type) {
            return false;
        }
    }

    return true;
}

/* Orders the live party members by agility and rebuilds the command row list
 * from the surviving ones, after sizing the enemy side. */
MATCH void Battle_BuildCommandOrder(void) {
    BattleRank entries[BATTLE_PARTY_CHARACTERS_COUNT];
    BattleRank held;
    u8         n;
    u16        total;
    u8         i;
    u8         count;
    u16        agility;
    u16        maximum;

    total   = 0;
    maximum = 0;
    for (i = BATTLE_PARTY_CHARACTERS_COUNT; i < COMBATANT_COUNT; i++) {
        if (D_801463BA == 0 || (ENEMY_COMBATANT(i).turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(i)) {
                agility = ENEMY_COMBATANT(i).stats.agility;
                total += agility;
                if (maximum < agility) {
                    maximum = agility;
                }
            }
        }
    }
    for (n = (u8)total >> 8, i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (D_801463BA == 0 || (g_Game.members[i].u.turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerCommand(i)) {
                entries[n].value = g_Game.members[i].chr.stats.agility;
                entries[n].index = i;
                n++;
            }
        }
    }
    count = n;
    if (count >= 2) {
        for (n = 0; n < count - 1; n++) {
            for (i = n + 1; i < count; i++) {
                if (entries[n].value < entries[i].value) {
                    held       = entries[n];
                    entries[n] = entries[i];
                    entries[i] = held;
                }
            }
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        D_801462F6[i] = 0xFF;
    }
    g_Battle.command_count = 0;
    for (i = 0; i < count; i++) {
        if (Battle_CanBattlerCommand((u8)entries[i].index)) {
            D_801462F6[(s8)g_Battle.command_count] = entries[i].index;
            g_Battle.command_count++;
        }
    }
}
