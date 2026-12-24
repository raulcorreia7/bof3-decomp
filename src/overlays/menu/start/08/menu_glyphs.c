#include "start_08.h"

/* Glyph cell drawing. */

static void Menu_SetGlyphPage(u16 line_index);

#define GLYPH_COL(c) ((u8)((c) % 21))
#define GLYPH_ROW(c) ((u8)((c) / 21))

/* func_801E33E8 */
MATCH u8* Menu_DrawGlyphAt(s16 x, s16 y, u8 color, u8* cursor, u8 glyph_left, u8 glyph_right) {
    POLY_FT4* poly;

    Menu_SetGlyphPage(0);
    poly = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(poly);
    switch (*cursor) {
        case 0:
        case 1:
        case 255:
            return cursor + 1;
        case 21:
            cursor += 1;
            setXYWH(poly, x, y, glyph_right - glyph_left, 12);
            setUVWH(poly, glyph_left + ((*cursor + 0x64) % 21) * 12, ((*cursor + 0x64) / 21) * 12,
                    glyph_right - glyph_left, 12);
            PSX_SET_NEUTRAL_RGB(poly);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            return cursor + 1;
        case 18:
        case 19:
            cursor += 1;
            setXYWH(poly, x, y, glyph_right - glyph_left, 12);
            setUVWH(poly, glyph_left + GLYPH_COL(*cursor) * 12, GLYPH_ROW(*cursor) * 12, glyph_right - glyph_left, 12);
            PSX_SET_NEUTRAL_RGB(poly);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 256);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            return cursor + 1;
        default:
            setXYWH(poly, x, y, glyph_right - glyph_left, 12);
            if (*cursor < 0x5B) {
                setUVWH(poly, glyph_left + GLYPH_COL(*cursor) * 12, GLYPH_ROW(*cursor) * 12, glyph_right - glyph_left,
                        12);
            } else {
                setUVWH(poly, glyph_left + ((*cursor + 0x23) % 21) * 12, ((*cursor + 0x23) / 21) * 12,
                        glyph_right - glyph_left, 12);
            }
            PSX_SET_NEUTRAL_RGB(poly);
            poly->clut  = GetClut((color & 0xF) * 16, STAGE_PALETTE_Y);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            return cursor + 1;
    }
}

/* func_801E3E34 */
MATCH static void Menu_SetGlyphPage(u16 line_index) {
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, line_index));
}

/* Merged from menu_camp.c */
/* The camp steps: set up, choose a command, update. */

/* func_801E3E88 */
MATCH void Menu_UpdateCampStep(void) {
    g_MenuCampStepHandlers[g_GameEntrySubstate]();
}

/* func_801E3EC4 */
MATCH void Menu_CampInit(void) {
    u8*    hint;
    Actor* work;
    Actor* tail;

    hint              = &g_SaveData.emi_loaded_character_index;
    g_Game.flags      = 0;
    g_Game.walk_flags = 0;
    *hint             = 0;
    g_Game.current    = g_BattlePartyBattlers;
    SELF_SET(g_BattlePartyBattlers);
    Party_MemberLoadSprite(CHAR_ID_RYU_YOUNG, 0);
    SELF(Actor)->header.flags        = ACTOR_FLAG_IN_USE;
    g_Game.current->chr.character_id = CHAR_ID_RYU_YOUNG;
    work                             = SELF(Actor);
    work->draw_layer                 = 0;
    tail                             = SELF(Actor);
    work->screen_x                   = 0x10A;
    work->screen_y                   = 0x51;
    tail->scale_flag                 = 0;
    SELF(Actor)->timer               = 1;
    SELF(Actor)->active_flags        = 0x81;
    SELF(Actor)->vars[3]             = 4;
    SELF(Actor)->timer               = 0;
    Script_Select((SELF(Actor)->vars[3] + 8) & BYTE_MASK);
    g_TitleChoiceCursor           = 1;
    *hint                         = 0xFF;
    g_TitleChoiceTopBrightness    = 0x80;
    D_80148694                    = 0;
    g_TitleChoiceBottomBrightness = 0x40;
    g_MenuCampStep                = 0;
    /* FAKE: retail takes the step counter's address before the increment. */
    (*(CampMenuStepCounter*)&g_GameEntrySubstate).rows[0] += 1;
}

/* func_801E4024 */
MATCH void Menu_UpdateCampChoice(void) {
    SYS_DISPATCH_BYTE(g_MenuCampChoiceStepHandlers, g_MenuCampStep);
}

/* func_801E4060 */
MATCH void Menu_CampChoiceBegin(void) {
    Menu_DrawBackdrop();
    g_MenuSelectValue = 2;
    g_MenuCampStep += 1;
}

/* func_801E40A0 */
MATCH void Menu_CampChoiceDelay(void) {
    u8* timer;

    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        g_MenuCampStep++;
    }
}

/* func_801E411C */
MATCH void Menu_CampChoiceScanCards(void) {
    u16* flag_word;
    s32  packed;
    u8   next_state;

    Menu_DrawBackdrop();
    UI_TextDraw(70, 190, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_CHECKING_CARD));
    flag_word = (u16*)&g_UIMessageState.flags;
    *flag_word |= 2;
    packed = Menu_ScanSaveCards();

    if ((((u16)packed >> 8) == 0) || ((packed & 0xF) == 0)) {
        g_TitleHasSaveFile = 1;
    } else if ((((u16)packed >> 8) == 2) && ((packed & 0xF) == ((u16)packed >> 8))) {
        g_TitleHasSaveFile = 0;
        UI_MessageRequest(MSG_SYSTEM_NO_MEMORY_CARD);
    } else if ((((((u16)packed >> 8) - 2) < 2U) && ((packed & 0xF) == 3)) ||
               ((((u16)packed >> 8) == 3) && ((packed & 0xF) == 2))) {
        g_TitleHasSaveFile = 0;
        UI_MessageRequest(MSG_SYSTEM_MEMORY_CARD_FULL);
    } else if (((((u16)packed >> 8) == 1) && (((packed & 0xF) == 1) || ((packed & 0xF) != 0))) ||
               ((((u16)packed >> 8) != 0) && ((packed & 0xF) == 1))) {
        g_TitleHasSaveFile = 0;
    }
    next_state          = g_MenuCampStep + 1;
    g_TitleChoiceCursor = g_TitleHasSaveFile - 1;
    g_MenuCampStep      = next_state;
}

/* func_801E4288 */
MATCH void Menu_CampChoiceSetupSlide(void) {
    u8* state;

    state                         = &g_MenuSelectValue;
    *state                        = 0;
    g_TitleChoiceTopBrightness    = 0;
    g_TitleChoiceBottomBrightness = 0;
    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    Menu_DrawShadowBand(0xBE, *state);
    Menu_DrawTitleChoices(1);
    g_MenuCampStep += 1;
}

/* func_801E4318 */
MATCH void Menu_CampChoiceSlideIn(void) {
    u8* step;

    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    step = &g_MenuSelectValue;
    Menu_DrawShadowBand(0xBE, *step);
    Menu_DrawTitleChoices(1);
    *step += 0x10;
    g_TitleChoiceTopBrightness += 8;
    g_TitleChoiceBottomBrightness += 8;
    if (g_TitleHasSaveFile == 0) {
        if (g_TitleChoiceBottomBrightness >= 0x41) {
            g_TitleChoiceBottomBrightness = 0x40;
        }
    } else if (g_TitleChoiceTopBrightness >= 0x41) {
        g_TitleChoiceTopBrightness = 0x40;
    }
    if (g_MenuSelectValue == 0) {
        g_MenuCampStep += 1;
    }
}

/* func_801E441C */
MATCH void Menu_CampChoicePick(void) {
    Menu_DrawBackdrop();
    Menu_DrawTitleChoices(0);
    if (g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) {
        if ((g_TitleHasSaveFile != 0) && (g_PadStates[0].pressed & (PADLup | PADLdown))) {
            g_TitleChoiceCursor ^= 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
        if (g_TitleChoiceCursor != 0) {
            g_TitleChoiceTopBrightness += 8;
            if (g_TitleChoiceTopBrightness >= 0x81) {
                g_TitleChoiceTopBrightness = 0x80;
            }
            g_TitleChoiceBottomBrightness -= 8;
            CLAMP_MIN(g_TitleChoiceBottomBrightness, 0x40);
        } else {
            g_TitleChoiceTopBrightness -= 8;
            CLAMP_MIN(g_TitleChoiceTopBrightness, 0x40);
            g_TitleChoiceBottomBrightness += 8;
            if (g_TitleChoiceBottomBrightness >= 0x81) {
                g_TitleChoiceBottomBrightness = 0x80;
            }
        }
        if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) || (g_PadStates[0].pressed & PADstart)) {
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep += 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
        }
    }
}

/* func_801E45CC */
MATCH void Menu_CampChoiceEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = g_TitleChoiceCursor ? 2 : 3;
    } else {
        Menu_DrawBackdrop();
        Menu_DrawTitleChoices(0);
    }
}

/* func_801E462C */
MATCH void Menu_UpdateCamp(void) {
    g_MenuNameEntryStepHandlers[g_MenuCampStep]();
    Area_SceneDraw();
}

/* Merged from menu_name_entry.c */
/* The name entry steps. */

/* Start-overlay state byte and the prompt/effect hooks this state runs. */

/* func_801E4670 */
MATCH void Menu_NameEntryInit(void) {
    Party_InitDefaults();
    g_NameEntryBuffer    = g_NameEntryDraft;
    g_AreaDrawFlags      = AREA_DRAW_SORTED_RECORDS;
    g_NameEntryCharIndex = 0;
    g_NameEntryGridRow   = 0;
    g_NameEntryGridCol   = 0;
    g_NameEntryGridPage  = 2;
    Menu_DrawNameEntryScreen();
    UI_ModeSet(UI_MODE_FADE_IN);
    g_MenuCampStep += 1;
}

/* func_801E46F8 */
MATCH void Menu_NameEntryFadeIn(void) {
    Menu_DrawNameEntryScreen();
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep += 1;
    }
}

/* func_801E4744 */
MATCH void Menu_NameEntryPick(void) {
    u8  cell_index;
    u8  col;
    u8  row;
    u8* cell;
    s8  slot;
    u16 count;
    s32 input;

    Menu_DrawNameEntryScreen();
    input = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADL2 | PADR1 | PADR2));
    cell  = &g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol];
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row                = g_NameEntryGridRow - 1;
            g_NameEntryGridRow = row;
            if ((s8)row < 0) {
                g_NameEntryGridRow = 7;
            }
        } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row                = g_NameEntryGridRow + 1;
            g_NameEntryGridRow = row;
            if ((s8)row >= 8) {
                g_NameEntryGridRow = 0;
            }
        } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
    } else if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            g_NameEntryGridCol = 9;
        } else {
            do {
                col                = g_NameEntryGridCol - 1;
                g_NameEntryGridCol = col;
                if ((s8)col < 0) {
                    g_NameEntryGridCol = 0xB;
                }
            } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            g_NameEntryGridCol = 0;
        } else {
            do {
                col                = g_NameEntryGridCol + 1;
                g_NameEntryGridCol = col;
                if ((s8)col >= 0xC) {
                    g_NameEntryGridCol = 0;
                }
            } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
        }
    }
    if (g_PadStates[0].pressed & PADRdown) {
        cell = &g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol];
        switch (*cell) {
            case NAME_ENTRY_NEXT:
                if (g_NameEntryCharIndex < 4) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_NameEntryCharIndex += 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_BACK:
                if (g_NameEntryCharIndex != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_NameEntryCharIndex -= 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_QUIT:
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_MenuCampStep      = 0;
                g_GameEntrySubstate = 1;
                break;
            case NAME_ENTRY_START:
                g_PadStates[0].pressed |= PADstart;
                break;
            default:
                g_NameEntryDimmed = 0;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_NameEntryDraft[g_NameEntryCharIndex] = *cell;
                if (g_NameEntryCharIndex < 4) {
                    g_NameEntryCharIndex += 1;
                }
                break;
        }
    }
    if ((g_PadStates[0].pressed & PADRright) || (input & (PADR1 | PADR2))) {
        if (g_NameEntryCharIndex < 4) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex += 1;
        }
    } else if (g_PadStates[0].pressed & PADRleft) {
        if (g_NameEntryCharIndex != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex -= 1;
        }
    } else if (input & PADL1) {
        if (g_NameEntryCharIndex != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex -= 1;
        }
    } else if (input & PADL2) {
        if (g_NameEntryCharIndex != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex -= 1;
        }
    } else {
        if (g_PadStates[0].pressed & PADRup) {
            g_NameEntryDimmed = 0;
            cell_index        = g_NameEntryCharIndex & BYTE_MASK;
            if (cell_index != 0 && (g_NameEntryDraft[cell_index] == 0xFF || g_NameEntryDraft[cell_index] == 0)) {
                g_NameEntryCharIndex -= 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_NameEntryDraft[g_NameEntryCharIndex] = 0xFF;
            return;
        }
        if (g_PadStates[0].pressed & PADstart) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
            count = 5;
            for (slot = 4; slot >= 0; slot--) {
                if (g_NameEntryDraft[slot] != 0xFF) {
                    break;
                }
                count--;
            }
            if (count == 0) {
                for (slot = 0; slot < 5; slot++) {
                    g_NameEntryDraft[slot] = g_SaveData.characters[0].name[slot];
                }
            } else if (count < 5) {
                for (slot = 4; slot >= 0; slot--) {
                    if (g_NameEntryDraft[slot] != 0xFF) {
                        break;
                    }
                    g_NameEntryDraft[slot] = 0;
                }
            }
            for (slot = 0; slot < 5; slot++) {
                g_SaveData.characters[0].name[slot] = g_NameEntryDraft[slot];
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep += 1;
        }
    }
}

/* func_801E4E8C */
MATCH void Menu_NameEntryEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = 4;
    } else {
        Menu_DrawNameEntryScreen();
    }
}
