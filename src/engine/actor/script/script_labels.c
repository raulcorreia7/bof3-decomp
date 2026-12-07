/* The script label search. */
#include "engine/game/00/game_00.h"

/* func_801AC8F0 */
/* Seeks the label record the cursor refers to and returns its offset. */
/* func_801AC8F0 */
MATCH u16 Script_FindLabel(ScriptState* state, u8 wanted_id, ScriptStream base) {
    s32          offset = 0;
    u16          cursor;
    ScriptStream record;
    s32          opcode;

    cursor = state->cursor;
    if (!(cursor & ACTOR_SCRIPT_LABEL_FLAG)) {
        return cursor;
    }
    if (base[offset] == ACTOR_SCRIPT_FLOW_SKIP && base[offset + 1] == wanted_id) {
        goto done;
    }
loop:
    record = base + (u16)offset;
    opcode = record[0];
    if ((opcode & BYTE_MASK) == ACTOR_SCRIPT_MOTION_SET_ACTOR_MODE) {
        if (record[1] == ACTOR_MODE_ATTACH) {
            offset += 5;
        } else {
            offset += 2;
        }
    } else if ((opcode - ACTOR_SCRIPT_FLOW_RUN_SCRIPT) < 2U) {
        if (record[3] & ACTOR_SCRIPT_RUN_BEGIN) {
            offset += 5;
        } else {
            offset += 4;
        }
    } else {
        offset += s_ActorScriptLengths[opcode & BYTE_MASK];
    }
    if (base[(u16)offset] != ACTOR_SCRIPT_FLOW_SKIP || base[(u16)offset + 1] != wanted_id) {
        goto loop;
    }
done:
    return offset;
}
