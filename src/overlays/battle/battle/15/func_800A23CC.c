#include "battle_15.h"

MATCH void func_800A23CC(void) {
    Battle_MarkDamageApplied();
    Battle_TryAddStatus(0x20);
    Battle_TryAddStatus(0x80);
    Battle_TryAddStatus(0x08);
}
