#include "area041_13.h"

MATCH void func_801F3E80(void) {
    SELF(Actor)->vel.x = 16384;
    func_801F4118();
    SELF(Actor)->unk_0A = 7;
    SELF(Actor)->unk_04 = 1;
    g_Game.current->u.field.unk_122 -= 2;
}
