/* magic062: code that recurs in other battle magic overlays. */
#include "magic062_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801F00EC(void) {
    s16* angle;
    u16  phase;
    u8   count;

    Battle_ProjectRange();
    func_801F0910(RANDOM_MASK(3) | 0x20);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(func_801F026C);
    SELF(PartyMember)->unk_10 += 4;
    SELF(PartyMember)->unk_09 += SELF(PartyMember)->unk_0C;
    phase                           = SELF(PartyMember)->param.unk_0B + 2;
    SELF(PartyMember)->param.unk_0B = phase;
    phase &= 0x1F;
    angle                          = &D_1F800004;
    *angle                         = phase << 7;
    g_ScratchPadHalves             = SELF(PartyMember)->timer * SELF(PartyMember)->unk_10 + 0xB0;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + ((rsin(phase << 7) * g_ScratchPadHalves) >> 3);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + ((rcos(*angle) * g_ScratchPadHalves) >> 3);
    count                          = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer       = count;
    if (count == 0x10) {
        g_BattleEffectBattler->param.unk_0B--;
        Effect_Reset();
    }
}
