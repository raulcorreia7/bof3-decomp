#include "area082_13.h"

/* func_801F4190 */
MATCH void Area_AngelTowerSpinTurn(void) {
    Actor* work;
    Actor* band;
    Actor* actor;
    s32    value;
    s32    quotient;
    s32    roll;

    work     = SELF(Actor);
    value    = work->vel.z;
    quotient = value / 10000;
    value += quotient * (quotient - 10);
    work->unk_32 = (work->unk_32 - work->vel.z / 10000) & 0xFFD;
    work->vel.z  = value;
    if ((work->screen_x & 0x800) != (work->unk_32 & 0x800)) {
        work->param.unk_0B = ((s16)work->unk_32 >> 11) + 1;
    }
    band           = SELF(Actor);
    band->screen_x = band->unk_32;
    if ((u32)(band->vel.z - 680000) <= 340000u) {
        roll               = rand();
        SELF(Actor)->vel.x = roll & 0x1000;
        roll               = rand();
        SELF(Actor)->vel.y = roll & 0x1000;
    }
    if (SELF(Actor)->vel.z > 1019999) {
        roll               = rand();
        SELF(Actor)->vel.x = roll & 0x2000;
        roll               = rand();
        SELF(Actor)->vel.y = roll & 0x2000;
        if (g_ScriptVars[0] == 6) {
            g_ScriptVars[0]++;
        }
    }
    actor = SELF(Actor);
    if (actor->vel.z > 1369999) {
        actor->header.step++;
    }
    Area_AngelTowerSpinDrawImage();
}
