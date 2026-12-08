#ifndef SYS_TASK_H
#define SYS_TASK_H

#include "common/color.h"
#include "types.h"

/* The first three bytes of every task record (field actors, game slots, battle
 * effects, battlers, bmagic effect work): the live flags and the state machine
 * the dispatcher runs. Each record's bytes 0x03 and up differ in role. */
typedef struct TaskHeader {
    u8 flags;
    u8 mode;
    u8 step;
} TaskHeader;

ASSERT_SIZE(TaskHeader, 0x03);

/* The bytes of a task record a dispatch indexes by: mode and step in the header, then the third
 * state byte, then the variant a battle task's spawner picked. */
typedef struct TaskBytes {
    u8 flags;
    u8 mode;
    u8 step;
    u8 sub_step;
    u8 variant;
} TaskBytes;

ASSERT_OFFSET(TaskBytes, flags, 0x00);
ASSERT_OFFSET(TaskBytes, mode, 0x01);
ASSERT_OFFSET(TaskBytes, step, 0x02);
ASSERT_OFFSET(TaskBytes, sub_step, 0x03);
ASSERT_OFFSET(TaskBytes, variant, 0x04);
ASSERT_SIZE(TaskBytes, 0x05);

/* The word at +0x5C of a task record (Actor, SpawnedActor, BattleEffect, EnemyBattler, PartyMember):
 * a flags byte then three tint bytes. Scene and battle code read it whole to compare a packed tint,
 * as unsigned bytes, and as signed fade steps (emi/world00/area032/13 marker_work.c). */
typedef union ActorTint {
    s32 raw;

    struct {
        u8 flags;
        u8 r;
        u8 g;
        u8 b;
    } rgb;

    struct {
        s8 flags;
        s8 r;
        s8 g;
        s8 b;
    } delta;

    struct {
        u8    flags;
        RGBU8 color;
    } packed;

    struct {
        u16 phase_angle;
        u16 burst_timer;
    } halves;
} ActorTint;

ASSERT_SIZE(ActorTint, 0x04);

/* The state of an actor script run: the record at Actor +0x74, ScrollActor +0x74 and in the party field step. */
typedef struct ScriptState {
    /* 0x00 */ u8  flags;          /* ActorInteractionFlags, with bits 6 and 7 used by the move opcodes */
    /* 0x01 */ u8  wait_timer;     /* the frames the actor waits after its move ends */
    /* 0x02 */ u8  count;          /* a counter: the repeats a loop has left */
    /* 0x03 */ u8  script_index;   /* the row of the area script table to run */
    /* 0x04 */ u8  move_mode;      /* the type of move the script starts; 0 for none */
    /* 0x05 */ u8  direction;      /* the facing the script runs under */
    /* 0x06 */ u8  callback_index; /* the scenario callback row; 0xFF for none */
    /* 0x07 */ u8  steps;          /* the frames or half cells the started move runs for */
    /* 0x08 */ s16 message_id;     /* the message or scenario the script opens; 0xFFFF for none */
    /* 0x0A */ u16 cursor;         /* the offset of the opcode in the stream */
} ScriptState;

ASSERT_OFFSET(ScriptState, wait_timer, 0x01);
ASSERT_OFFSET(ScriptState, count, 0x02);
ASSERT_OFFSET(ScriptState, script_index, 0x03);
ASSERT_OFFSET(ScriptState, move_mode, 0x04);
ASSERT_OFFSET(ScriptState, direction, 0x05);
ASSERT_OFFSET(ScriptState, callback_index, 0x06);
ASSERT_OFFSET(ScriptState, steps, 0x07);
ASSERT_OFFSET(ScriptState, message_id, 0x08);
ASSERT_OFFSET(ScriptState, cursor, 0x0A);
ASSERT_SIZE(ScriptState, 0x0C);

#endif
