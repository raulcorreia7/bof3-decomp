/* Drop and bounce vertical motion steps for buff spikes and shield gems. */
#ifndef BMAGIC_BUFF_SPIKE_STEPS_INC_C
#define BMAGIC_BUFF_SPIKE_STEPS_INC_C

#define BMAGIC_BUFF_SPIKE_STEP_COMMON(draw_glow, draw_body, extra_decl, finish_stmt) \
    s32          timer;                                                              \
    s32          vel;                                                                \
    PartyMember* task;                                                               \
    extra_decl   Battle_ProjectRange();                                              \
    draw_glow((RANDOM_MASK(3)) | 0x18);                                              \
    BMAGIC_DRAW_IN_ACTOR_MATRIX(draw_body);                                          \
    if (g_FrameCount & 0x1) {                                                        \
        SELF(PartyMember)->arg.count += 1;                                           \
    }                                                                                \
    task          = SELF(PartyMember);                                               \
    timer         = task->timer - 1;                                                 \
    vel           = task->vars[2] + task->vars[5];                                   \
    task->timer   = timer;                                                           \
    task->vars[2] = vel;                                                             \
    COORD_INT(task->pos.z) += vel;                                                   \
    if ((timer & BYTE_MASK) == 0) {                                                  \
        finish_stmt;                                                                 \
        SELF(PartyMember)->header.step += 1;                                         \
    }

#define BMAGIC_BUFF_SPIKE_DROP_BODY(draw_glow, draw_body)                                                                                                             \
    BMAGIC_BUFF_SPIKE_STEP_COMMON(draw_glow, draw_body, PartyMember* reset;, reset = SELF(PartyMember); reset->vars[2] = -0x10; reset->timer = 8; reset->vars[5] = 4)

#define BMAGIC_BUFF_SPIKE_BOUNCE_BODY(draw_glow, draw_body) BMAGIC_BUFF_SPIKE_STEP_COMMON(draw_glow, draw_body, , SELF(PartyMember)->timer = 28 - SELF(PartyMember)->param.timer)

#endif
