/* The save file load and verify steps, leaving the camp, the name entry grid and the save slots. */
#include "start_08.h"

MATCH void SAVE_RunLoadVerify(void) {
    u32* clear;
    u8*  src;
    u8*  dst;
    /* FAKE: retail keeps the byte count in a0. */
    FAKE_REG(u16, i, "a0");
    u16 stored;
    u32 sum;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus != CARD_EVENT_OK) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    } else {
        clear = MEM_PTR(u32, SAVE_IMAGE_ADDR);
        for (i = 0; i < 1792; i++) {
            *clear++ = 0;
        }
        TEXT_Format(g_UITextFormatBuffer, g_SaveFileNameFormat, g_SaveSlotFirst);
        if (SAVE_AccessFile(1, g_UITextFormatBuffer, 1, SAVE_FILE_SIZE, 0) != -1) {
            stored     = D_800C1A70;
            D_800C1A70 = 0;
            sum        = 0;
            src        = MEM_PTR(u8, SAVE_IMAGE_ADDR);
            dst        = &D_801448D8;
            for (i = 0; i < SAVE_CHECKSUM_LENGTH; i++) {
                *dst = *src;
                sum += *src++;
                dst++;
            }
            g_Game.flags = D_80145025;
            if ((sum & SAVE_CHECKSUM_MASK) != stored) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                g_SaveCardStatus = SAVE_LOAD_STATUS_BAD_CHECKSUM;
            } else {
                if (g_SndMono_nv == 0) {
                    SsSetStereo();
                } else {
                    SsSetMono();
                }
                D_80148654       = 0x3C;
                g_SaveCardStatus = SAVE_LOAD_STATUS_LOADED;
            }
        }
    }
    g_MenuCampStep = 0xD;
}

/* func_801E5BCC */
MATCH void Menu_LoadGameSlotsOut(void) {
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots((g_MenuStartTimer * 0x50) + SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    g_MenuStartTimer += 1;
    if (g_MenuStartTimer == 4) {
        g_MenuCampStep = 2;
    }
}

/* func_801E5C68 */
MATCH void Menu_LoadGameReportStatus(void) {
    u8* timer;
    u16 step;

    step = 3;
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    g_MenuStartReturnStep = 2;
    switch (g_SaveCardStatus) {
        case CARD_EVENT_TIMEOUT:
            D_801ED7FC = 0xC;
            break;
        case CARD_EVENT_NEW:
            D_801ED7FC = 0xD;
            break;
        case CARD_EVENT_ERROR:
            D_801ED7FC = 0xE;
            break;
        case CARD_EVENT_CAPACITY:
            D_801ED7FC = 0xF;
            break;
        case SAVE_LOAD_STATUS_LOADED:
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            D_801ED7FC            = 0xB;
            g_MenuStartReturnStep = 0xF;
            break;
        case SAVE_LOAD_STATUS_NO_FILE:
            D_801ED7FC = 0x11;
            break;
        case SAVE_LOAD_STATUS_BAD_CHECKSUM:
            D_801ED7FC = 0x12;
            break;
        case SAVE_LOAD_STATUS_NO_CARD:
            D_801ED7FC            = 0xC;
            g_MenuStartReturnStep = 0;
            step                  = 1;
            break;
        default:
            D_801ED7FC = 0x10;
            break;
    }
    UI_TextDraw(28, 21, 0, TEXT_LENGTH_MAX, UI_MessageGetText(D_801ED7FC + 0xA6));
    /* The retail code reaches the countdown byte through its address. */
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0 || (g_MenuStartReturnStep == 0xF && --*(timer = &D_80148654) == 0)) {
        if (g_MenuStartReturnStep != 0xF) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        }
        g_GameEntrySubstate = step;
        g_MenuCampStep      = g_MenuStartReturnStep;
    }
}

/* func_801E5E30 */
MATCH void Menu_LoadGameShowMessage(void) {
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    switch (D_801ED7FC) {
        case 0:
            break;
        case 5:
            Menu_DrawCardPanel(0x62, 0x4C, D_801ED870, g_SaveCardPort, 0);
            break;
        case 10:
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            break;
    }
    UI_TextDraw(28, 21, 0, TEXT_LENGTH_MAX, UI_MessageGetText(D_801ED7FC + 0xA6));
    g_MenuStartTimer -= 1;
    if (g_MenuStartTimer == 0) {
        g_MenuCampStep = g_MenuStartReturnStep;
    }
}

/* func_801E5F34 */
MATCH void Menu_LoadGameFadeOut(void) {
    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    WinDrawCueText(28, 21, 0xB1);
    UI_ModeSet(UI_MODE_FADE_OUT);
    g_MenuStartTimer = 0x1E;
    g_MenuCampStep += 1;
}

MATCH void SAVE_RunLoadRestore(void) {
    u8  countdown;
    s32 i;

    countdown        = g_MenuStartTimer;
    g_MenuStartTimer = countdown - 1;
    if (countdown == 0) {
        for (i = 0; (i & BYTE_MASK) < 9U; i++) {
            g_InputMasks[i & BYTE_MASK] = D_80145594[i & BYTE_MASK];
        }
        if (D_801ED18C != 0) {
            g_InputMasks[INPUT_SLOT_MOVE]    = PADRright;
            g_InputMasks[INPUT_SLOT_SPEAK]   = PADRdown;
            g_InputMasks[INPUT_SLOT_ACTION]  = PADRup;
            g_InputMasks[INPUT_SLOT_MENU]    = PADRleft;
            g_InputMasks[INPUT_SLOT_VIEW]    = PADR1;
            g_InputMasks[INPUT_SLOT_CHANGE]  = PADL1;
            g_InputMasks[INPUT_SLOT_CONFIRM] = PADRdown;
            g_InputMasks[INPUT_SLOT_CANCEL]  = PADRup;
            g_InputMasks[INPUT_SLOT_UNUSED]  = PADselect;
        }
        g_Game.party_size = Party_CountOrder(PARTY_ORDER_FIELD);
        EMI_ArchiveLoadFamily(g_EmiLoadedCharacterIndex & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PLP);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1);
        }
        EMI_ArchiveLoadFamily(g_EmiLoadedCharacterIndex & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1);
        }
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        {
            u8* src;
            s8* dst;

            src = (u8*)&g_SaveData;
            dst = &g_ScenarioState;
            memcpy(dst, src, 0x10);
            g_SceneFlags = (u32*)g_SaveData.scene_flag_rows[*dst];
        }
        g_ScriptVars[0] = g_SavedScriptVars[0];
        g_ScriptVars[1] = g_SavedScriptVars[1];
        g_ScriptVars[2] = g_SavedScriptVars[2];
        g_ScriptVars[3] = g_SavedScriptVars[3];
        Scene_LoadOverlay();
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1);
        }
        g_GameEntrySubstate = 4;
        g_MenuCampStep      = 0;
    }
    if (WINDOW_EFFECT_BUSY()) {
        if (g_PadStates[0].held & PADstart) {
            D_801ED18C = 1;
        }
        Menu_DrawClutStrip(g_WindowClut);
        MENU_DRAW_HEADER();
        SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
        UI_TextDraw(28, 21, 0, TEXT_LENGTH_MAX, UI_MessageGetText(0xB1));
    }
}

MATCH void Menu_ExitCamp(void) {
    u16* count;
    u8   i;

    if (WINDOW_EFFECT_IDLE()) {
        for (i = 0; i < CHAR_INDEX_COUNT; i++) {
            func_801E7210(i);
            Char_RebuildStats(&g_Characters[i]);
        }
        if (D_801ED7EC != 0) {
            count               = &g_GameEntryState;
            g_GameEntrySubstate = 0;
            (*count)++;
        } else {
            SYS_ThreadReplace(Game_RunMain);
        }
        g_MenuStep.state = 0;
        D_80148653       = 0;
        D_80148655       = 0;
    }
}

/* Start-overlay state bytes and the prompt bank this unit walks. */

/* func_801E6388 */
MATCH void Menu_DrawCampMember(s32 overlay_x, s32 overlay_y) {
    s32 base_x = overlay_x;
    s32 base_y = overlay_y;

    UI_WindowDraw((base_x + 3) & HALF_MASK, (base_y + 3) & HALF_MASK, 125, 47, 0, g_WindowStyle);
    Menu_DrawPortrait((base_x + 6) & HALF_MASK, (base_y + 2) & HALF_MASK, 0U, 0U);
    UI_TextDraw((base_x + 59), (base_y + 25), (D_801ED105 != 0) * 2, CHARACTER_NAME_LENGTH, s_CampMenuState);
    UI_CursorDrawName((s16)(base_x + ((u32)D_801ED7DC * 8 + 0x3B)), (s16)(base_y + 0x25), 8, 0);
    base_x <<= 0x10;
    base_y <<= 0x10;
    UI_SpriteDrawRun(base_x >> 0x10, base_y >> 0x10, &D_801ECFB8, 0);
}

/* Character grid of the name entry window. */
MATCH void Menu_DrawNameEntryGrid(u8 page, s16 grid_x, s32 grid_y) {
    NameEntryLabels labels;
    u16             base_y;
    s16             x;
    s16             y;
    u16             row;
    u16             col;
    u8*             cell;
    u16             cursor_x;

    memcpy(&labels, &D_801D0F00, sizeof(labels));
    base_y = grid_y;
    UI_WindowDraw(grid_x & HALF_MASK, base_y, 272, 123, 0, g_WindowStyle);
    cell = D_801ECDBC[page & BYTE_MASK][0];
    y    = base_y + 6;
    for (row = 0; row < 8; row++) {
        x = grid_x + 4;
        for (col = 0; col < 12; col++) {
            if (col == 10 && row >= 3) {
                switch (*cell) {
                    case NAME_ENTRY_NEXT:
                        UI_TextDraw(x, y, 4, 5, labels.next);
                        break;
                    case NAME_ENTRY_BACK:
                        UI_TextDraw(x, y, 4, 5, labels.back);
                        break;
                    case NAME_ENTRY_QUIT:
                        UI_TextDraw(x, y, UI_TEXT_HIGHLIGHT, 5, labels.quit);
                        break;
                    case NAME_ENTRY_START:
                        UI_TextDraw(x, y, UI_TEXT_HIGHLIGHT, 5, labels.start);
                        break;
                }
            } else if (col != 11 || row < 3) {
                UI_TextDraw(x, y, 0, 1, cell);
            }
            if (col == 4 || col == 9) {
                x += 0x1C;
            } else {
                x += 0x14;
            }
            cell++;
        }
        y += 0xE;
    }
    x = (s16)(grid_x + 6) + D_801ED7E0 * 0x14;
    y = base_y + 8 + D_801ED7E4 * 0xE;
    if (D_801ED7E0 >= 5) {
        x += 8;
    }
    if (D_801ED7E0 >= 10) {
        x += 8;
    }
    if (D_801ED7E0 == 11 && D_801ED7E4 >= 3) {
        x -= 0x14;
    }
    cursor_x = x;
    UI_CursorDraw(cursor_x, y & HALF_MASK, 0);
}

/* The commands the name entry screen labels, in g_NameEntryCommandLabels order. */
#define NAME_ENTRY_COMMAND_COUNT  4

/* The control window, relative to its (x, y). */
#define CONTROLS_WINDOW_INSET     3
#define CONTROLS_WINDOW_WIDTH     0x78
#define CONTROLS_WINDOW_HEIGHT    0x2F

/* The panel sprite at the window's right: sprite id, position, texture page and CLUT. */
#define CONTROLS_SPRITE_ID        0x2C
#define CONTROLS_SPRITE_X         0x50
#define CONTROLS_SPRITE_Y         5
#define CONTROLS_SPRITE_TPAGE_X   0x340
#define CONTROLS_SPRITE_TPAGE_Y   0x100
#define CONTROLS_SPRITE_CLUT_X    0xC0
#define CONTROLS_SPRITE_CLUT_Y    (STAGE_PALETTE_Y + 1)

/* One row per command label; the footer icons take the row after them. */
#define CONTROLS_ROW_Y            6
#define CONTROLS_ROW_HEIGHT       8
#define CONTROLS_FOOTER_Y         (CONTROLS_ROW_Y + NAME_ENTRY_COMMAND_COUNT * CONTROLS_ROW_HEIGHT)

/* Columns: the button icon beside each label, the dot grid, the labels and the footer icons. */
#define CONTROLS_BUTTON_X         0xE
#define CONTROLS_PAIR_X           0xA
#define CONTROLS_DOT_X            0x1A
#define CONTROLS_DOT_STEP         4
#define CONTROLS_LABEL_X          0x2A
#define CONTROLS_ICON_STEP        8
#define CONTROLS_LABEL_LENGTH     0x10

/* The dot grid beside the labels. */
#define CONTROLS_DOT_ROWS         5
#define CONTROLS_DOT_COLUMNS      3

/* Menu_DrawPanelIcon cells: the button beside each command, the footer row and the pair at the footer's left. */
#define CONTROLS_ICON_OK          0x1D
#define CONTROLS_ICON_DEL         0x1C
#define CONTROLS_ICON_NEXT        0x1B
#define CONTROLS_ICON_BACK        0x1E
#define CONTROLS_ICON_BUTTONS_V   0
#define CONTROLS_ICON_FOOTER_V    0x13
#define CONTROLS_ICON_PAIR_FIRST  4
#define CONTROLS_ICON_PAIR_SECOND 5
#define CONTROLS_ICON_PAIR_V      2

/* The icon palettes on the menu CLUT row, and the icon and sprite brightness. */
#define MENU_ICON_CLUT_Y          STAGE_PALETTE_Y
#define CONTROLS_BUTTON_CLUT_X    0x30
#define CONTROLS_ICON_SHADE       0x7F
#define CONTROLS_SPRITE_SHADE     0x80

/* func_801E6784 */
MATCH s32 Menu_DrawNameEntryControls(u8 page, s32 x, s32 y) {
    SPRT*   sprite;
    UvRect* rect;
    u16     left;
    u16     top;
    u16     row;
    u16     column;

    left = x;
    top  = y;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    UI_WindowDraw(x + CONTROLS_WINDOW_INSET, y + CONTROLS_WINDOW_INSET, CONTROLS_WINDOW_WIDTH, CONTROLS_WINDOW_HEIGHT, 0, g_WindowStyle);

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, CONTROLS_SPRITE_TPAGE_X, CONTROLS_SPRITE_TPAGE_Y));
    rect   = UI_SpriteGetRect(CONTROLS_SPRITE_ID, 1);
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    SetSemiTrans(sprite, 0);
    setXY0(sprite, x + CONTROLS_SPRITE_X, y + CONTROLS_SPRITE_Y);
    setUV0(sprite, rect->u, rect->v);
    setWH(sprite, rect->w, rect->h);
    setClut(sprite, CONTROLS_SPRITE_CLUT_X, CONTROLS_SPRITE_CLUT_Y);
    setRGB0(sprite, CONTROLS_SPRITE_SHADE, CONTROLS_SPRITE_SHADE, CONTROLS_SPRITE_SHADE);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    for (row = 0; row < NAME_ENTRY_COMMAND_COUNT; row++) {
        UI_TextDrawString(x + CONTROLS_LABEL_X, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 0, CONTROLS_LABEL_LENGTH, g_NameEntryCommandLabels[row]);
    }

    /* The footer icons, on the row after the last label (row is NAME_ENTRY_COMMAND_COUNT here). */
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 0, CONTROLS_ICON_FOOTER_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X + CONTROLS_ICON_STEP, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 1, CONTROLS_ICON_FOOTER_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X + 2 * CONTROLS_ICON_STEP, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 2, CONTROLS_ICON_FOOTER_V, GetClut(0, MENU_ICON_CLUT_Y),
                       CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X + 3 * CONTROLS_ICON_STEP, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 3, CONTROLS_ICON_FOOTER_V, GetClut(0, MENU_ICON_CLUT_Y),
                       CONTROLS_ICON_SHADE);

    for (row = 0; row < CONTROLS_DOT_ROWS; row++) {
        for (column = 0; column < CONTROLS_DOT_COLUMNS; column++) {
            UI_TextDrawString(left + column * CONTROLS_DOT_STEP + CONTROLS_DOT_X, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 0, 1, g_NameEntryGridDot);
        }
    }

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y, CONTROLS_ICON_OK, CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y + CONTROLS_ROW_HEIGHT, CONTROLS_ICON_DEL, CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y),
                       CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y + 2 * CONTROLS_ROW_HEIGHT, CONTROLS_ICON_NEXT, CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y),
                       CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y + 3 * CONTROLS_ROW_HEIGHT, CONTROLS_ICON_BACK, CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y),
                       CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_PAIR_X, top + CONTROLS_FOOTER_Y, CONTROLS_ICON_PAIR_FIRST, CONTROLS_ICON_PAIR_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_PAIR_X + CONTROLS_ICON_STEP, top + CONTROLS_FOOTER_Y, CONTROLS_ICON_PAIR_SECOND, CONTROLS_ICON_PAIR_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);

    return func_801AF390(left, top, g_NameEntryControlsFrame, 0);
}

#include "overlays/menu/shared/SAVE_DrawSlots.h"

/* Prompt row/column state bytes and the prompt draw helper. */

MATCH void func_801E6D88(s32 prompt_x) {
    if (D_801ED86C != 0) {
        prompt_x &= BYTE_MASK;
        func_801E6E18(96, 80, 0, D_801ED864, prompt_x);
        func_801E6E18(92, 112, 1, D_801ED868, prompt_x);
    } else {
        func_801E6E18(96, 96, 0, D_801ED864, prompt_x & BYTE_MASK);
    }
}

/* Draws one 16-row sprite at (x, y), first as an additive-blend halo when blend is set, then the plain sprite. */
MATCH void func_801E6E18(s16 x, s16 y, s32 row, s32 shade, u8 blend) {
    SPRT* sprite;
    u8    widths[2] = {0x80, 0x90};
    u8    gray;
    u8    col;

    col  = row;
    gray = shade;
    if (blend != 0) {
        GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 896, 0) & HALF_MASK);
        sprite = (SPRT*)g_GfxPrimCursor;
        SetSprt(sprite);
        setXY0(sprite, x, y);
        setUV0(sprite, 0, row * 16);
        setWH(sprite, widths[col], 16);
        setClut(sprite, 0, STAGE_PALETTE_Y + 11);
        setRGB0(sprite, shade * 2, shade * 2, shade * 2);
        SetSemiTrans(sprite, blend);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
    }
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 0) & HALF_MASK);
    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setXY0(sprite, x, y);
    setUV0(sprite, 0, row * 16);
    setWH(sprite, widths[col], 16);
    setClut(sprite, 32, STAGE_PALETTE_Y + 3);
    setRGB0(sprite, gray, gray, gray);
    SetSemiTrans(sprite, blend);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801E7000 */
MATCH void Menu_DrawNameEntryScreen(void) {
    s32 resource;

    Menu_DrawClutStrip(g_WindowClut);
    MENU_DRAW_HEADER();
    resource = 0xBB;
    if (g_FrameCount & 0x40) {
        resource = 0xBA;
    }
    WinDrawCueText(28, 21, resource);
    Menu_DrawCampMember(0x20, 0x2B);
    Menu_DrawNameEntryControls(D_801ED7E8, 0xA8, 0x2B);
    Menu_DrawWindowFrame(18, 97, 36, 17);
    Menu_DrawNameEntryGrid(D_801ED7E8, 0x18, 0x67);
    SELF(Actor)->timer = SELF(Actor)->timer + 1;
    if (SELF(Actor)->timer >= 10) {
        SELF(Actor)->timer  = 0;
        SELF(Actor)->unk_06 = (SELF(Actor)->unk_06 + 1) & 0x7;
        Script_Select((SELF(Actor)->unk_06 + 8) & BYTE_MASK);
    }
    Area_AddActor();
    Script_AnimStepLoop();
}

/* func_801E715C */
MATCH u8 Menu_RollSum(s32 range_low, s32 range_high, s32 draw_count) {
    s32 range;
    s32 sum;
    u8  count;
    u8  i;

    sum   = 0;
    i     = 0;
    count = draw_count & BYTE_MASK;
    if (count != 0) {
        range = ((range_high & BYTE_MASK) - (range_low & BYTE_MASK)) + 1;
        do {
            i++;
            sum += range_low + RANDOM_MOD(range);
        } while ((i & BYTE_MASK) < count);
    }
    return sum;
}

MATCH void func_801E7210(u32 panel_index) {
    u8* src;
    u8* dst;
    u8  a;
    u8  b;
    u8  c;

    panel_index &= BYTE_MASK;
    src    = &s_PanelIconSelectors[panel_index * 3];
    dst    = &D_8014866C[panel_index * 5];
    a      = src[0];
    b      = src[1];
    c      = src[2];
    dst[0] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dst[1] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dst[2] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dst[3] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dst[4] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dst[0] = 0;
    dst[1] = 0;
    dst[2] = 0;
    dst[3] = 0;
    dst[4] = 0;
}

/* func_801E7348 */
MATCH s32 Menu_ScanSaveCards(void) {
    u8   buffer[2];
    u8   count;
    u8   matched;
    u8   total;
    u8   i;
    u32  value;
    u32  shift;
    s32  masked;
    s32  bumped;
    u32* count_word;

    buffer[1] = 0;
    buffer[0] = 0;
    for (g_SaveCardPort = 0; g_SaveCardPort < 2; g_SaveCardPort++) {
        SAVE_AccessFile(0, 0, 0, 0, 0);
        if (g_SaveCardStatus == CARD_EVENT_OK || g_SaveCardStatus == CARD_EVENT_NEW) {
            count   = func_801EFCA8(D_801D0F14, 0x10);
            matched = 0;
            total   = 0;
            /* Each 0x18-byte save row holds a name and its packed count word at 0x14. */
            for (i = 0; i < count; i++) {
                if (strncmp((char*)(g_SaveCardDirectory + i * 0x18), g_SaveFileNameFormat, 0x10) == 0) {
                    matched += 1;
                }
                count_word = (u32*)((u8*)&D_8018E9A4 + i * 0x18);
                value      = *count_word;
                shift      = value >> 13;
                masked     = total & BYTE_MASK;
                if ((value & 0x1FFF) != 0) {
                    bumped = masked + 1;
                    total  = bumped + shift;
                } else {
                    total = masked + shift;
                }
            }
            if (matched == 0) {
                if (total == 15) {
                    buffer[g_SaveCardPort] = 3;
                } else {
                    buffer[g_SaveCardPort] = 1;
                }
            }
        } else {
            buffer[g_SaveCardPort] = 2;
        }
    }
    return buffer[1] | (buffer[0] << 8);
}

/* Icon geometry: five u16 fields per icon, a 10-byte stride. */
#define START08_ICON_STRIDE 10u

/* func_801E7514 */
MATCH void Menu_DrawIconSprite(s32 x, s32 y, s32 icon, s32 palette) {
    SPRT* sprite;
    u32   geom;

    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setRGB0(sprite, 32, 32, 32);
    geom = (u8)icon * START08_ICON_STRIDE;
    setXY0(sprite, x, y);
    setUV0(sprite, *(u16*)((u8*)D_801ED1FC + geom), *(u16*)((u8*)D_801ED1FE + geom));
    setWH(sprite, *(u16*)((u8*)D_801ED200 + geom), *(u16*)((u8*)D_801ED202 + geom));
    sprite->clut = (*(u16*)((u8*)D_801ED204 + geom) << 6);
    GFX_AddPrim((u8)palette, sizeof(SPRT));
}

void Menu_DrawIconSprite(s32 x, s32 y, s32 icon, s32 palette); /* extern */

/* func_801E7608 */
MATCH void Menu_DrawBackdrop(void) {
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 704, 256));
    Menu_DrawIconSprite(0x1A, 0x18, 0, 2);
    Menu_DrawIconSprite(0x10A, 0x88, 1, 2);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 576, 256));
    Menu_DrawIconSprite(-6, 0x1C, 2, 2);
    Menu_DrawIconSprite(0xDA, 0x1C, 3, 2);
}

MATCH void func_801E7720(s16 tile_x, s8 tile_type) {
    TILE* tile;
    s32   tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 704, 256);
    GFX_AddDrawMode(tpage);
    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, 0, tile_x);
    setWH(tile, SCREEN_WIDTH, 13);
    tile->b0 = tile_type;
    tile->g0 = tile_type;
    tile->r0 = tile_type;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801E77F0 */
MATCH void Menu_ClearSaveSlots(void) {
    SaveSlotRow* slot;
    u8*          first;
    u8           i;
    u8           j;
    s32          offset;

    first                           = &g_SaveSlots[0].bytes.card_index;
    g_SaveSlots[2].bytes.card_index = GAME_NONE;
    g_SaveSlots[1].bytes.card_index = GAME_NONE;
    *first                          = 0xFF;
    slot                            = (SaveSlotRow*)((u8*)&g_SaveSlots[0].bytes.card_index - 0x15);
    for (j = 0; j < BATTLE_PARTY_CHARACTERS_COUNT; j++) {
        i = 0;
        if (g_SaveSlotCount != 0) {
            do {
                offset = i * 24;
                if ((&D_8018E9A1)[offset] - '0' == j) {
                    SAVE_AccessFile(1, &g_SaveCardDirectory[offset], 1, 0x1C, 0xEA0);
                    *slot                  = *(SaveSlotRow*)0x800C26A0;
                    slot->bytes.card_index = i;
                }
                i++;
            } while (i < g_SaveSlotCount);
        }
        slot++;
    }
}

MATCH s32 func_801E792C(void) {
    return 3;
}

/* func_801E7934 */
MATCH s32 Menu_Ability_RestoreHpByInt20(u8 character_index, u8 target_index, u8 record_index) {
    s32 value;
    u16 amount;
    u8  updated;
    s32 result;

    value   = g_Characters[character_index].stats.intelligence;
    amount  = (value + 0x64) / 5;
    updated = Char_HPRestore(target_index, amount, record_index) & BYTE_MASK;
    result  = 4;
    if (updated) {
        result = 1;
    }
    return result;
}

/* func_801E79A8 */
MATCH s32 Menu_Ability_RestoreHpByInt40(s32 character_index, s32 quarter_limit, s32 record_index) {
    s32        result;
    u16        step;
    Character* rec;

    rec  = &g_Characters[character_index & BYTE_MASK];
    step = (rec->stats.intelligence + 0x64) * 0x28 / 100;

    if (Char_HPRestore(quarter_limit & BYTE_MASK, step & HALF_MASK, record_index & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7A28 */
MATCH s32 Menu_Ability_RestoreHpFull(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;

    if (Char_HPRestore(target_index & BYTE_MASK, 0, use_battle_record & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7A60 */
MATCH s32 Menu_Ability_RestoreHpByInt40Party(s32 character_index, s32 intelligence_step, s32 slot_count) {
    u8  index;
    u8  updated;
    u16 amount;
    s32 result;

    updated = 0;
    index   = 0;
    for (; index < Party_CountOrder(PARTY_ORDER_FIELD); index++) {
        amount = (((g_Characters[character_index & BYTE_MASK].stats.intelligence + 0x64) * 0x28) / 100);
        updated |= Char_HPRestore(g_Game.members[index].character_index, amount, slot_count & BYTE_MASK);
    }
    result = 4;
    if (updated) {
        result = 1;
    }
    return result;
}

/* func_801E7B48 */
MATCH s32 Menu_Ability_RestoreHpByInt120Party(s32 caster_index, s32 target_index, s32 use_battle_record) {
    u32 index;
    u8  count;
    s32 i;
    s32 found;
    s32 use_battle_copy;
    s32 result;

    use_battle_copy = use_battle_record;
    found           = 0;
    i               = 0;
    for (;;) {
        count = Party_CountOrder(PARTY_ORDER_FIELD);
        index = i & BYTE_MASK;
        if (index >= count) {
            break;
        }
        i++;
        found |= Char_HPRestore(g_Game.members[index].character_index, ((g_Characters[caster_index & BYTE_MASK].stats.intelligence + 0x64) * 0x78 / 100) & HALF_MASK, use_battle_copy & BYTE_MASK);
    }
    result = 4;
    if (found & BYTE_MASK) {
        result = 1;
    }
    return result;
}

/* func_801E7C38 */
MATCH s32 Menu_Ability_CurePoison(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;

    if (Char_ClearStatus(target_index & BYTE_MASK, STATUS_POISONED, use_battle_record & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

MATCH s32 func_801E7C70(void) {
    return 4;
}

/* func_801E7C78 */
MATCH s32 Menu_Ability_CureConfusionPoison(s32 caster_index, s32 target_index, s32 use_battle_record) {
    s32 result;

    if (Char_ClearStatus(target_index & BYTE_MASK, 0xA0U, use_battle_record & BYTE_MASK) & BYTE_MASK) {
        result = 1;
    } else {
        result = 4;
    }

    return result;
}

/* func_801E7CB0 */
MATCH s32 Menu_Ability_RestoreHpFullCureConfusionPoison(s32 caster_index, u8 target_index, u8 use_battle_record) {
    s32 result;

    result = Char_HPRestore(target_index, 0, use_battle_record);
    result |= Char_ClearStatus(target_index, STATUS_CONFUSED | STATUS_POISONED, use_battle_record);
    result &= BYTE_MASK;
    if (result == 0) {
        return 4;
    }
    return 1;
}

/* The 0xA4-byte rows of g_Characters are Character records (include/game/character.h); the 0x140-byte rows of D_80145F04 carry the same AP halfword at +0x16. */

/* func_801E7D20 */
MATCH s32 Menu_Ability_Use(s32 character_index, s32 target_index, s32 ability_id, s32 use_battle_record) {
    Character* record;
    s32        character;
    u8         ability;
    s32        cost;

    if (use_battle_record & BYTE_MASK) {
        record = &g_Game.members[character_index & BYTE_MASK].chr;
    } else {
        record = &g_Characters[character_index & BYTE_MASK];
    }

    ability = ability_id;
    cost    = Char_AbilityGetCost(character_index & BYTE_MASK, ability, 0) & BYTE_MASK;
    if (record->ap < (u32)cost) {
        return 0;
    }

    if ((u32)((ability_id - ABILITY_HEAL) & BYTE_MASK) < 6) {
        cost = ability_id - 0x45;
    } else if ((u32)((ability_id + 0x52) & BYTE_MASK) < 6) {
        cost = ability_id + 0x53;
    } else if (ability == ABILITY_REMEDY || ability == ABILITY_REMEDY_SKILL) {
        cost = 8;
    } else if (ability == ABILITY_NOTING_80) {
        cost = 7;
    } else {
        cost = (ability == ABILITY_CURE) ? 9 : 0;
    }

    character = character_index & BYTE_MASK;
    ability   = D_801ED224[cost & BYTE_MASK](character, target_index & BYTE_MASK, use_battle_record & BYTE_MASK);
    if ((ability & BYTE_MASK) == 1 || (ability & BYTE_MASK) == 5) {
        record->ap -= Char_AbilityGetCost(character, ability_id & BYTE_MASK, 0) & BYTE_MASK;
    }

    return ability & BYTE_MASK;
}

MATCH s32 func_801E7EB4(void) {
    return 2;
}

MATCH s32 func_801E7EBC(u8 character_index, u8 record_index) {
    return (Char_HPRestore(character_index, 20, record_index) & BYTE_MASK) == 0 ? 3 : 0;
}
