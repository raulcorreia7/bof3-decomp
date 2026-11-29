#include "area075_13.h"

MATCH void func_801F2D88(void) {
    SELF(Actor)->unk_0A = SELF(Actor)->unk_0A + SELF(Actor)->vel.x;
    SELF(Actor)->vel.x  = 0;
    func_801F2E64(SELF(Actor)->unk_06, 0);
}
