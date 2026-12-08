/* Orbits a buff spike or shield gem outward around the target battler and clears when done. */
#define BMAGIC_BUFF_SPIKE_ORBIT_BODY(draw_glow, draw_body, clear_actor)                                               \
    s16* angle;                                                                                                       \
    u16  phase;                                                                                                       \
    u8   count;                                                                                                       \
    Battle_ProjectRange();                                                                                            \
    draw_glow(RANDOM_MASK(3) | 0x20);                                                                                 \
    BMAGIC_DRAW_IN_ACTOR_MATRIX(draw_body);                                                                           \
    SELF(PartyMember)->vars[1] += 4;                                                                                  \
    SELF(PartyMember)->arg.count += SELF(PartyMember)->vars[0];                                                       \
    phase                          = SELF(PartyMember)->param.timer + 2;                                              \
    SELF(PartyMember)->param.timer = phase;                                                                           \
    phase &= 0x1F;                                                                                                    \
    angle              = &g_ScratchPad.cells.halves[2];                                                               \
    *angle             = phase << 7;                                                                                  \
    g_ScratchPadHalves = SELF(PartyMember)->timer * SELF(PartyMember)->vars[1] + 0xB0;                                \
    SELF(PartyMember)->pos.x.fixed =                                                                                  \
        g_BattleEffectBattler->pos.x.fixed + ((rsin(phase << 7) * g_ScratchPadHalves) >> 3);                          \
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + ((rcos(*angle) * g_ScratchPadHalves) >> 3); \
    count                          = SELF(PartyMember)->timer + 1;                                                    \
    SELF(PartyMember)->timer       = count;                                                                           \
    if (count == 0x10) {                                                                                              \
        g_BattleEffectBattler->param.timer--;                                                                         \
        clear_actor();                                                                                                \
    }
