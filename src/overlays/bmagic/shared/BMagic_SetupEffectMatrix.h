#ifndef BMAGIC_SETUP_EFFECT_MATRIX_H
#define BMAGIC_SETUP_EFFECT_MATRIX_H

#include "common/fixed.h"
#include "game/game.h"
#include "match/match.h"
#include "psx/mem.h"
#include "psyq/libgte.h"
#include "slus/data.h"
#include "slus/exports.h"

/* Sets up the effect matrix from the task position and frame. */
/* func_801EF2F0 (magic158), func_801EF284 (magic166) */
#define BMAGIC_SETUP_EFFECT_MATRIX()                                              \
    SVECTOR      pos;                                                             \
    SVECTOR      rot;                                                             \
    MATRIX       matrix;                                                          \
    long         flags;                                                           \
    PartyMember* work;                                                            \
    s32          roll;                                                            \
                                                                                  \
    PushMatrix();                                                                 \
    work   = g_Self;                                                              \
    rot.vx = 0x400;                                                               \
    rot.vy = 0xE00;                                                               \
    if (work->param.tick & 1) {                                                   \
        roll = g_FrameCount ^ 0x1F;                                               \
    } else {                                                                      \
        roll = g_FrameCount;                                                      \
    }                                                                             \
    rot.vz = (roll & 0x1F) << 7;                                                  \
    FAKE_KEEP_ORDER(); /* FAKE: keeps the roll store before the position load. */ \
    pos.vx = (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;            \
    pos.vy = (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;            \
    pos.vz = -COORD_INT(SELF(PartyMember)->pos.z) / 2;                            \
    RotTrans(&pos, (VECTOR*)matrix.t, &flags);                                    \
    RotMatrix(&rot, &matrix);                                                     \
    MulMatrix2(&g_CameraMatrix, &matrix);                                         \
    SetRotMatrix(&matrix);                                                        \
    SetTransMatrix(&matrix)

#endif
