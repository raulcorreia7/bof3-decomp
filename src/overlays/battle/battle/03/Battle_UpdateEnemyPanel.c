#include "battle_03.h"

/* Four state handlers; the binary keeps the table at this address and no
 * header declares it. */

/* 0x118-byte enemy work records; the records are anchors that the code addresses by
 * byte offset. The record's action points and cap are read through the
 * EnemyBattler record. */

/* advances the battle menu panel: dispatches the state handler,
 * copies the selected enemy's figures and the panel fields into the panel
 * record, closes the panel when the slot becomes blocked, and toggles the
 * enemy record's 0x2000 flag from the record's shutter counters.
 */
/* func_801E960C */
MATCH void Battle_UpdateEnemyPanel(void) {
    BattlePanelTask* task;
    BattlePanelTask* panel;
    u8*              cell;
    u32              slot;
    u32              offset;
    u16              flags;
    Callback         handlers[4];

    memcpy(handlers, g_BattleEnemyPanelStepRoutines, sizeof(handlers));

    handlers[BATTLE_PANEL_TASK->state]();

    task = BATTLE_PANEL_TASK;
    cell = D_801EB35C + task->selection.slot * 0x118;
    Battle_DispatchPanelTaskStep(&task->ratio, (cell + 0x2C), &task->max_hp, &task->hp, (cell + 0x20), &task->cursor, &task->pad_16[2], &task->unk_08);

    if (Battle_SlotIsBlocked(BATTLE_PANEL_TASK->selection.slot) != 0) {
        panel = BATTLE_PANEL_TASK;
        if (panel->cursor == 0) {
            panel->state = 3;
        }
    }

    slot   = BATTLE_PANEL_TASK->selection.slot - 3;
    offset = slot * 0x118;
    if (g_BattleEnemyBattlers[slot].hp < (g_BattleEnemyBattlers[slot].stats.max_hp >> 2)) {
        /* Retail reads the status through its own address, not the EnemyBattler row. */
        flags = *(u16*)(D_801EB6B2 + offset) | 0x2000;
    } else {
        flags = *(u16*)(D_801EB6B2 + offset) & 0xDFFF;
    }
    *(u16*)(D_801EB6B2 + offset) = flags;
}
