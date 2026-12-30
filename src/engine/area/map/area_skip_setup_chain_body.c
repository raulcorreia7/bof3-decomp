#include "engine/game/00/game_00.h"

u32 D_801958F0 = 0;

/* func_801A46E8 */
/* Steps over the records of one if-chain branch up to its end code, or stops at the next else-if. */
/* func_801A46E8 */
MATCH u8* Area_SkipSetupChainBody(u8* cursor) {
    u8 keep_going;
    u8 opcode;

    keep_going = 1;
    while (keep_going) {
        ReturnValueIfNull(cursor, NULL);
        opcode = *cursor;
        if (opcode >= AREA_SETUP_CONTROL_IF) {
            switch (opcode) {
                case AREA_SETUP_CONTROL_IF:
                case AREA_SETUP_CONTROL_IF_NOT:
                case AREA_SETUP_CONTROL_IF_CHAIN:
                case AREA_SETUP_CONTROL_SET_SCENARIO_ID_BYTE:
                case AREA_SETUP_CONTROL_SET_SCENARIO_ID:
                    cursor = Area_SkipSetupBranch(cursor);
                    break;
                case AREA_SETUP_CONTROL_CHAIN_ELSE_IF:
                    return cursor;
                case AREA_SETUP_CONTROL_CHAIN_BRANCH_END:
                    keep_going = 0;
                    cursor += 1;
                    break;
                case AREA_SETUP_CONTROL_CHAIN_ELSE:
                    cursor += 1;
                    break;
                    PORT(default : return NULL;)
            }
        } else {
            cursor += s_ScriptOpcodeLengths[opcode >> 4];
        }
    }
    return cursor;
}

/* The setup chain skip and the if skip. */

/* func_801A4798 */
/* Steps over a 0xF0 or 0xF1 block. */
/* func_801A4798 */
MATCH u8* Area_SkipSetupIf(u8* script) {
    u8 opcode;

    /* The barrier keeps the +3 cursor bump below the callee-save stores. */
    /* FAKE: FAKE_BARRIER holds the retail store order. */
    FAKE_ORDER_FENCE();
    script += 3;
    opcode = *script;
    while (opcode != AREA_SETUP_CONTROL_BLOCK_END) {
        PORT(if (opcode == AREA_SETUP_CONTROL_STREAM_END) return script;)
        if (opcode >= AREA_SETUP_CONTROL_IF) {
            if (opcode < AREA_SETUP_CONTROL_BLOCK_ELSE) {
                script = Area_SkipSetupBranch(script);
            }
            ReturnValueIfNull(script, NULL);
            if (*script == AREA_SETUP_CONTROL_BLOCK_ELSE) {
                script++;
            }
        } else {
            script += s_ScriptOpcodeLengths[opcode >> 4];
        }
        opcode = *script;
    }
    return script + 1;
}
