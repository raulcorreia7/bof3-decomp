#include "start_08.h"

extern s8 D_80148656; /* local: s8 read; a sibling copy is u8 */

/* func_801D24AC */
MATCH void Menu_StartStep6Step1(void) {
    u8 count;

    UI_MessageSetVariable(0, 5, g_Characters[g_CharSlot[g_PartyFieldOrder[D_80148656]]].name);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x12;
    Menu_DrawClutStrip(g_WindowClut);
    count      = D_80148654;
    D_80148654 = count + 0xFF;
    if (count == 0) {
        D_80148651 += 1;
    }
}
