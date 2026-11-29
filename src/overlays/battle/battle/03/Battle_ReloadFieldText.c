#include "battle_03.h"

MATCH void Battle_ReloadFieldText(void) {
    /* FAKE: volatile-drop cast lets the scheduler hoist the
     * epilogue load above the store. */
    u8* state = (u8*)&g_Battle.phase.sub_step;

    Battle_SaveMemberStats(0);
    Battle_SaveMemberStats(1);
    Battle_SaveMemberStats(2);
    UI_PanelResetTasks();
    EMI_ArchiveLoad(EMI_SLOT_AFLDKWA);
    *state = *state + 1;
}
