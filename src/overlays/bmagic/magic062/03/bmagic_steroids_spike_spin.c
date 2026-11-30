/* magic062: code that recurs in other battle magic overlays. */
#include "magic062_03.h"
#include "menu/clock.h"

/* func_801EFF68 */
MATCH static void BMagic_SteroidsSpikeSpin(void) {
    s32 value;
    s32 value2;
    u8  value3;

    Battle_ProjectRange();
    if ((SELF(PartyMember)->work[0] == 4) && (SELF(PartyMember)->timer < 5U)) {
        value2 = RANDOM_MASK(3) | 0x40;
    } else {
        value2 = RANDOM_MASK(3) | 0x18;
    }
    BMagic_SteroidsSpikeDrawGlow(value2);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_SteroidsSpikeDraw);
    if (SELF(PartyMember)->work[0] < 4) {
        value                      = SELF(PartyMember)->work[1] + 1;
        SELF(PartyMember)->work[1] = value;
        if (!(value & 0x7)) {
            SELF(PartyMember)->work[0] += 1;
        }
    }
    SELF(PartyMember)->arg.count += SELF(PartyMember)->work[0];
    if (SELF(PartyMember)->work[0] == 4) {
        value3                   = SELF(PartyMember)->timer - 1;
        SELF(PartyMember)->timer = value3;
        if (!(value3 & BYTE_MASK)) {
            if (SELF(PartyMember)->param.tick == 0) {
                SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
            }
            SELF(PartyMember)->work[1] = 8;
            SELF(PartyMember)->work[2] = 8;
            SELF(PartyMember)->work[5] = 8;
            SELF(PartyMember)->header.step += 1;
        }
    }
}
