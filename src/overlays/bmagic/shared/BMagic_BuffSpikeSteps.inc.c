s32          timer;
s32          vel;
PartyMember* task;
#ifdef BMAGIC_SPIKE_DROP_MODE
PartyMember* reset;
#endif

Battle_ProjectRange();
BMAGIC_SPIKE_DRAW_GLOW((RANDOM_MASK(3)) | 0x18);
BMAGIC_DRAW_IN_ACTOR_MATRIX(BMAGIC_SPIKE_DRAW_BODY);
if (g_FrameCount & 0x1) {
    SELF(PartyMember)->arg.count += 1;
}
task          = SELF(PartyMember);
timer         = task->timer - 1;
vel           = task->vars[2] + task->vars[5];
task->timer   = timer;
task->vars[2] = vel;
COORD_INT(task->pos.z) += vel;
if ((timer & BYTE_MASK) == 0) {
#ifdef BMAGIC_SPIKE_DROP_MODE
    reset          = SELF(PartyMember);
    reset->vars[2] = -0x10;
    reset->timer   = 8;
    reset->vars[5] = 4;
#else
    SELF(PartyMember)->timer = 28 - SELF(PartyMember)->param.timer;
#endif
    SELF(PartyMember)->header.step += 1;
}

#undef BMAGIC_SPIKE_DRAW_GLOW
#undef BMAGIC_SPIKE_DRAW_BODY
#ifdef BMAGIC_SPIKE_DROP_MODE
#undef BMAGIC_SPIKE_DROP_MODE
#endif
