#include "sisyou_00.h"

/* Stock list (stride 0x140 per entry) and the character records' master id byte at +0x1B (stride 0xA4). */

/* Front-end phase byte owned by the main executable. */

/* func_801D3390 */
MATCH void Master_Step4Step5(void) {
    s32 i;

    if (g_MenuMasterBannerLock != 0) {
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
        g_MenuMasterStep    = 6;
        g_MenuMasterSubStep = 0;
    } else {
        for (i = 0; i < 5; i++) {
            /* FAKE: shift form avoids the phantom stack slot * 0x140 allocates. */
            g_TextVariables[0][i] = g_Characters[g_Game.members[g_MenuMasterCursor].character_index].name[i];
        }
        g_TextVariables[0][5]                                                                  = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_id             = 0xFF;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_level          = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[0] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[1] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[2] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[3] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[4] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[5] = 0;
        MESSAGE_START_WAIT((s16)(g_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_DISMISSED));
        g_MenuMasterSubStep += 1;
    }
}
