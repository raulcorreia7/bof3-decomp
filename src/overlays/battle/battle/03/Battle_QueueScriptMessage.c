#include "battle_03.h"

/* func_801DEBC4 */
MATCH void Battle_QueueScriptMessage(u32 script_index, u32 event_index) {
    u16 event_id;

    event_id = D_801EB09C[script_index & BYTE_MASK][event_index & BYTE_MASK];
    Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(event_id));
}
