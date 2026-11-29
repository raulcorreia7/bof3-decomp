#include "area120_13.h"

MATCH void func_801F3D94(void) {
    if ((MEM(u32, SELF(Actor)->vel.x) & 0xFFFF00) != 0x20800) {
        SELF(Actor)->header.step = 2;
    }
    Area_GaistDrawPulse(0xE0, 0x70, 2, 0);
}
