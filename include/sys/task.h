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
        u8    flags;
        RGBU8 rgb; /* 0x5D */
    } bytes;

    struct {
        s8    flags;
        RGBS8 delta; /* 0x5D */
    } steps;

    struct {
        u16 unk_5C;
        u16 unk_5E;
    } halves;
} ActorTint;

ASSERT_SIZE(ActorTint, 0x04);

#endif
