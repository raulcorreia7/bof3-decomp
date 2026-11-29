#include "magic079_03.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

void BMagic_DrainStart(void);

/* func_801EEC04 */
MATCH void BMagic_DrainTask(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_DrainStart, func_801EED38);
}

/* func_801EEC5C */
MATCH void BMagic_DrainStart(void) {
    u8           i;
    u32          slot;
    PartyMember* work;

    SELF(PartyMember)->param.unk_0B = 0;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(1, 43) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = i;
        g_BattleEffects[slot].header.step  = 0;
        g_BattleEffects[slot].arg.unk_09   = 0x10;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.unk_0B    = SELF(PartyMember)->param.unk_0B + 1;
    }
    SND_SEQueueSelection(0x100);
    SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
}
