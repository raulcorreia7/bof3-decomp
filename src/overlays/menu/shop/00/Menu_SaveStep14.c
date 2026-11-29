#include "shop_00.h"

/* shop_00.h declares SAVE_AccessFile void; this unit reads its s8 result. */

/* func_801D5894 */
MATCH void Menu_SaveStep14(void) {
    char date_label[24];
    char save_name[64];

    g_SaveSlotCount = 3;
    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus == CARD_EVENT_OK) {
        TEXT_Format(g_UITextFormatBuffer, D_801D0C20, g_SaveSlotFirst);
        TEXT_Format(g_UITextFormatBuffer, D_801D0C68, g_PlayClock.hours, g_PlayClock.minutes, g_PlayClock.seconds);
        strcpy(save_name, (char*)g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, D_801D0C20, g_SaveSlotFirst);
        strcpy(date_label, (char*)g_UITextFormatBuffer);
        if (((SaveAccessCallback)SAVE_AccessFile)(1, date_label, 0x200, 0, 0) != -1) {
            D_801E6108 = g_SaveSlotFirst + 1;
            SAVE_BuildSlotImage();
            if (D_801E60FC != 0) {
                D_801E60FC -= 1;
                D_801E610C += 1;
            }
            if (((SaveAccessCallback)SAVE_AccessFile)(1, date_label, 2, SAVE_FILE_SIZE, 0) != -1) {
                g_SaveCardStatus = SAVE_WRITE_STATUS_CREATED;
                g_MenuStep.state = 0xC;
                D_80148654       = 0x3C;
                D_801E60F0       = 2;
                return;
            }
        }
        if (g_SaveCardStatus == CARD_EVENT_ERROR) {
            g_SaveCardStatus = SAVE_WRITE_STATUS_WRITE_FAILED;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
    g_MenuStep.state = 0xC;
}
