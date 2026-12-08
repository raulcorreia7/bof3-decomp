/* Advances a fire spark outward while counting down to clear it and decrement its parent counter. */
#define BMAGIC_FIRE_SPARK_FADE(counter, clear_actor)                                                                            \
    s16* angle_cell;                                                                                                            \
    s32  phase;                                                                                                                 \
    u8   count;                                                                                                                 \
    angle_cell = &g_ScratchPad.cells.halves[2];                                                                                 \
    phase      = SELF(PartyMember)->param.timer;                                                                                \
    SELF(PartyMember)->vars[0] += 1;                                                                                            \
    *angle_cell                    = phase << 9;                                                                                \
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin((s16)(phase << 9)) * SELF(PartyMember)->vars[0]; \
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->vars[0];       \
    count                          = SELF(PartyMember)->timer - 1;                                                              \
    SELF(PartyMember)->timer       = count;                                                                                     \
    if (count == 0) {                                                                                                           \
        (counter) -= 1;                                                                                                         \
        clear_actor();                                                                                                          \
    }
