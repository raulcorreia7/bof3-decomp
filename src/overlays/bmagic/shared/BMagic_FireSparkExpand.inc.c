/* Expands a fire spark outward along its radial angle until its frame counter expires. */
#define BMAGIC_FIRE_SPARK_EXPAND(speed)                                                             \
    PartyMember* task;                                                                              \
    s16*         angle_cell;                                                                        \
    s32          direction;                                                                         \
    s32          velocity;                                                                          \
    task       = SELF(PartyMember);                                                                 \
    angle_cell = &g_ScratchPad.cells.halves[2];                                                     \
    direction  = task->param.timer;                                                                 \
    task->vars[0] += (speed);                                                                       \
    *angle_cell                    = Shl32(direction, 9);                                           \
    velocity                       = rsin((s16)(Shl32(direction, 9))) * SELF(PartyMember)->vars[0]; \
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;                 \
    velocity                       = rcos(*angle_cell) * SELF(PartyMember)->vars[0];                \
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;                 \
    if (--SELF(PartyMember)->arg.count == 0) {                                                      \
        SELF(PartyMember)->header.step += 1;                                                        \
    }
