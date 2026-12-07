#include "shared/etc.h"
#include "menu/save_data.h"

/* start_08.h cannot be included here: it declares D_80148654 and D_80148665 as plain bytes; this unit polls both as volatile. */
extern volatile u8 D_80148654;
extern u8          D_80148656;
extern volatile u8 D_80148665;
extern u8          D_801ED648;

/* func_801D7240 */
MATCH void Menu_StartCursorReset(void) {
    u8 state;
    u8 pending;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    func_801D9110();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    /* Volatile on the timer and the latched byte keeps the retail store order: plain loads are hoisted above the timer store. */
    D_80148654 = 5;
    state      = D_80148651;
    pending    = D_80148665;
    D_801ED648 = 0;
    D_80148656 = pending;
    D_80148651 = state + 1;
}
