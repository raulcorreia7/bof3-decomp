/* magic082: code that recurs in other battle magic overlays. */
#include "magic082_03.h"

/* func_801F0260 */
MATCH static void BMagic_SteroidsSpikeOrbit(void) {
    s16* angle;
    u16  phase;
    u8   count;

    Battle_ProjectRange();
    BMagic_SteroidsSpikeDrawGlow(RANDOM_MASK(3) | 0x20);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_SteroidsSpikeDraw);
    SELF(PartyMember)->work[1] += 4;
    SELF(PartyMember)->arg.count += SELF(PartyMember)->work[0];
    phase                         = SELF(PartyMember)->param.tick + 2;
    SELF(PartyMember)->param.tick = phase;
    phase &= 0x1F;
    angle                          = &D_1F800004;
    *angle                         = phase << 7;
    g_ScratchPadHalves             = SELF(PartyMember)->timer * SELF(PartyMember)->work[1] + 0xB0;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + ((rsin(phase << 7) * g_ScratchPadHalves) >> 3);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + ((rcos(*angle) * g_ScratchPadHalves) >> 3);
    count                          = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer       = count;
    if (count == 0x10) {
        g_BattleEffectBattler->param.tick--;
        Effect_Reset();
    }
}
