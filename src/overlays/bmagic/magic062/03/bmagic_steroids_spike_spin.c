/* magic062: code that recurs in other battle magic overlays. */
#include "magic062_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "menu/clock.h"

MATCH void func_801EFF68(void) {
    s32 value;
    s32 value2;
    u8  value3;

    Battle_ProjectRange();
    if ((SELF(PartyMember)->unk_0C == 4) && (SELF(PartyMember)->timer < 5U)) {
        value2 = RANDOM_MASK(3) | 0x40;
    } else {
        value2 = RANDOM_MASK(3) | 0x18;
    }
    func_801F0910(value2);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(func_801F026C);
    if (SELF(PartyMember)->unk_0C < 4) {
        value                     = SELF(PartyMember)->unk_10 + 1;
        SELF(PartyMember)->unk_10 = value;
        if (!(value & 0x7)) {
            SELF(PartyMember)->unk_0C += 1;
        }
    }
    SELF(PartyMember)->unk_09 += SELF(PartyMember)->unk_0C;
    if (SELF(PartyMember)->unk_0C == 4) {
        value3                   = SELF(PartyMember)->timer - 1;
        SELF(PartyMember)->timer = value3;
        if (!(value3 & BYTE_MASK)) {
            if (SELF(PartyMember)->param.tick == 0) {
                SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
            }
            SELF(PartyMember)->unk_10 = 8;
            SELF(PartyMember)->unk_14 = 8;
            SELF(PartyMember)->unk_20 = 8;
            SELF(PartyMember)->header.step += 1;
        }
    }
}
