/* The name entry steps. */
#include "start_08.h"
#include "menu/save_data.h"

/* Start-overlay state byte and the prompt/effect hooks this state runs. */

/* func_801E4670 */
MATCH void Menu_NameEntryInit(void) {
    Party_InitDefaults();
    D_801ED7D8      = s_CampMenuState;
    g_AreaDrawFlags = AREA_DRAW_SORTED_RECORDS;
    D_801ED7DC      = 0;
    D_801ED7E4      = 0;
    D_801ED7E0      = 0;
    D_801ED7E8      = 2;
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
    cell  = &g_NameEntryGrid[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0];
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row        = D_801ED7E4 - 1;
            D_801ED7E4 = row;
            if ((s8)row < 0) {
                D_801ED7E4 = 7;
            }
        } while (g_NameEntryGrid[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row        = D_801ED7E4 + 1;
            D_801ED7E4 = row;
            if ((s8)row >= 8) {
                D_801ED7E4 = 0;
            }
        } while (g_NameEntryGrid[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
    } else if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            D_801ED7E0 = 9;
        } else {
            do {
                col        = D_801ED7E0 - 1;
                D_801ED7E0 = col;
                if ((s8)col < 0) {
                    D_801ED7E0 = 0xB;
                }
            } while (g_NameEntryGrid[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            D_801ED7E0 = 0;
        } else {
            do {
                col        = D_801ED7E0 + 1;
                D_801ED7E0 = col;
                if ((s8)col >= 0xC) {
                    D_801ED7E0 = 0;
                }
            } while (g_NameEntryGrid[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0] == 0);
        }
    }
    if (g_PadStates[0].pressed & PADRdown) {
        cell = &g_NameEntryGrid[D_801ED7E8][(s8)D_801ED7E4][(s8)D_801ED7E0];
        switch (*cell) {
            case NAME_ENTRY_NEXT:
                if (D_801ED7DC < 4) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    D_801ED7DC += 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_BACK:
                if (D_801ED7DC != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    D_801ED7DC -= 1;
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
                D_801ED105 = 0;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                s_CampMenuState[D_801ED7DC] = *cell;
                if (D_801ED7DC < 4) {
                    D_801ED7DC += 1;
                }
                break;
        }
    }
    if ((g_PadStates[0].pressed & PADRright) || (input & (PADR1 | PADR2))) {
        if (D_801ED7DC < 4) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC += 1;
        }
    } else if (g_PadStates[0].pressed & PADRleft) {
        if (D_801ED7DC != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC -= 1;
        }
    } else if (input & PADL1) {
        if (D_801ED7DC != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC -= 1;
        }
    } else if (input & PADL2) {
        if (D_801ED7DC != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            D_801ED7DC -= 1;
        }
    } else {
        if (g_PadStates[0].pressed & PADRup) {
            D_801ED105 = 0;
            cell_index = D_801ED7DC & BYTE_MASK;
            if (cell_index != 0 && (s_CampMenuState[cell_index] == 0xFF || s_CampMenuState[cell_index] == 0)) {
                D_801ED7DC -= 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            s_CampMenuState[D_801ED7DC] = 0xFF;
            return;
        }
        if (g_PadStates[0].pressed & PADstart) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
            count = 5;
            for (slot = 4; slot >= 0; slot--) {
                if (s_CampMenuState[slot] != 0xFF) {
                    break;
                }
                count--;
            }
            if (count == 0) {
                for (slot = 0; slot < 5; slot++) {
                    s_CampMenuState[slot] = g_SaveData.characters[0].name[slot];
                }
            } else if (count < 5) {
                for (slot = 4; slot >= 0; slot--) {
                    if (s_CampMenuState[slot] != 0xFF) {
                        break;
                    }
                    s_CampMenuState[slot] = 0;
                }
            }
            for (slot = 0; slot < 5; slot++) {
                g_SaveData.characters[0].name[slot] = s_CampMenuState[slot];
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
