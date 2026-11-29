#include "engine/slus/slus.h"

/* func_8014D978 */
MATCH u8 Script_AnimStepLoop(void) {
    Actor* first_work;
    Actor* work;
    u8*    entry;
    u16    index;
    u8     result;

    first_work = SELF(Actor);
    result     = 0;
    if (--first_work->unk_4A == 0) {
        work  = SELF(Actor);
        index = work->script_pc;
        if ((index >> 1) == work->unk_49) {
            work->script_pc = 0;
            result          = 1;
        } else {
            entry = work->script + index;
            if (entry[0] >= 0x80U) {
                work->script_pc = (entry[1] * 2);
                result          = 1;
            }
        }
        Script_AnimStageStep();
    }
    return result;
}
