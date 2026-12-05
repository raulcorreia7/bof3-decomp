#ifndef SYS_TASK_H
#define SYS_TASK_H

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

ASSERT_SIZE(TaskBytes, 0x05);

#endif
