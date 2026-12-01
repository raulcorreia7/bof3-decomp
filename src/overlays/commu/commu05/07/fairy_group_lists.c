#include "commu05_07.h"

/* func_801D129C */
MATCH void Fairy_DrawBirthPage(s16 x, s16 y, u8 group) {
    s32 i;
    s16 row_y;
    u8* buffer;

    UI_TextDraw(x + 0x28, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_POPULATION_CHANGE));
    row_y = y + 0x14;
    Fairy_DrawReportIcon(x + 8, row_y, 0);
    UI_TextDraw(x + 0x18, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_BIRTH));
    buffer = g_UITextFormatBuffer;
    /* The row-count format and its two captions sit in the unit's data. */
    TEXT_Format(buffer, D_801D0C0C, g_FairyVillagePendingQueueCount);
    UI_TextDrawAscii(x + 0x6C, row_y, UI_TEXT_NORMAL, buffer);
    if (g_FairyVillagePendingQueueCount == 1) {
        UI_TextDraw(x + 0x84, row_y, UI_TEXT_NORMAL, 7, D_801D1974);
    } else {
        UI_TextDraw(x + 0x84, row_y, UI_TEXT_NORMAL, 7, D_801D196C);
    }
    for (i = 0; i < 20; i++) {
        if (i + group * 20 >= g_FairyVillagePendingQueueCount) {
            break;
        }
        UI_TextDraw(x + 0x12 + (i % 3) * 0x48, y + 0x2C + (i / 3) * 0x10, UI_TEXT_NORMAL, 5, D_801457E8[D_80145E48[group * 15 + i]]);
    }
}

/* func_801D14C8 */
MATCH void Fairy_DrawUpdatePage(s16 x, s16 y, u8 group) {
    s32 i;
    s32 j;
    s32 k;
    u8(*names)[5];

    UI_TextDraw((s16)(x + 0x52), (s16)y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, 0xEC));
    i     = (group & BYTE_MASK) * 8;
    j     = 0;
    names = D_801457E8;
next:
    if (i < g_FairyVillageUpdateCount) {
        if (D_801D197C[D_80145E60[i].type][1] != 0) {
            for (k = 0; k < 8; k++) {
                /* FAKE: the loop weight lifts the name table base over x and y in the allocator (s2 above s3/s4). */
                do {
                    g_TextVariables[0][k] = names[D_80145E60[i].fairy][k];
                } while (0);
            }
            g_TextVariables[0][5] = 0;
        }
        UI_TextDraw((s16)(x + 0x14), (s16)(y + 0x1C + j * 16), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, D_801D197C[D_80145E60[i].type][0]));
        i++;
        j++;
        if (j < 8) {
            goto next;
        }
    }
}

/* func_801D1670 */
MATCH static void Fairy_DrawReportStrip(s16 x, s16 y, u16 u, u16 v, u8 width) {
    SPRT* sprite;

    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x, y);
    setUV0(sprite, u, v);
    setWH(sprite, (width << 4) + 0x10, 0x10);
    sprite->clut = getClut(48, 482);
    setRGB0(sprite, 0x80, 0x80, 0x80);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D1724 */
MATCH void Fairy_DrawReportFrame(u16 x, u16 y) {
    s32 dy;
    s32 i;
    s32 j;
    s32 tpage;
    s16 row_y;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256);
    GFX_SET_DRAW_MODE(tpage);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    for (i = 0; i < 16; i++) {
        Fairy_DrawReportStrip(x + i * 0x10, y, D_801D199C[i][0], D_801D199C[i][1], 0);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            dy    = j * 0x10 + 0x10;
            row_y = y + dy;
            Fairy_DrawReportStrip(x + i * 0x40, row_y, (D_801D19DC[j][0] & 1) << 5, (D_801D19DC[j][0] << 3) & 0xF0, 1);
            Fairy_DrawReportStrip(x + i * 0x40 + 0x20, row_y, (D_801D19DC[j][1] & 1) << 5, (D_801D19DC[j][1] << 3) & 0xF0, 1);
        }
    }
    for (i = 0; i < 16; i++) {
        Fairy_DrawReportStrip(x + i * 0x10, y + 0xB0, D_801D19BC[i][0], D_801D19BC[i][1], 0);
    }
}
