/* The setup chain skip and the if skip. */
#include "engine/game/00/game_00.h"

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
        if (opcode >= AREA_SETUP_CONTROL_IF) {
            if (opcode < AREA_SETUP_CONTROL_BLOCK_ELSE) {
                script = Area_SkipSetupBranch(script);
            }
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
