#include "battle_03.h"

MATCH void func_801E74B8(void) {
    StepRoutines5 handlers;

    handlers = D_801D0F58;
    handlers.steps[SELF(PartyMember)->header.mode]();
}
