#include "start_08.h"

extern u8 D_80148656; /* local: u8 read; a sibling copy is s8 */

/* func_801D244C */
MATCH void Menu_StartStep6Step0(void) {
    Menu_DrawClutStrip(g_WindowClut);
    func_801D29A4();
    D_80148656 = 0;
    D_80148654 = 8;
    D_80148651 += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
}
