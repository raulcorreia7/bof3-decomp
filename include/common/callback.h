#ifndef COMMON_CALLBACK_H
#define COMMON_CALLBACK_H

#include "types.h"

/* Callback is the plain void(void) entry used by dispatch tables and engine registrations. */
typedef void (*Callback)(void);
typedef void (*SceneActorCallback)(void* entity, void* scene_flags);
typedef void (*ActorModeCallback)(void* actor);

/* N step routines a task indexes by its step. A record, not a bare array: the dispatchers copy the
 * whole table to the stack before they index it, and an array gives no assignment that compiles to
 * that copy. */
typedef struct StepRoutines2 {
    Callback steps[2];
} StepRoutines2;

ASSERT_SIZE(StepRoutines2, 0x8);

typedef struct StepRoutines3 {
    Callback steps[3];
} StepRoutines3;

ASSERT_SIZE(StepRoutines3, 0xc);

typedef struct StepRoutines4 {
    Callback steps[4];
} StepRoutines4;

ASSERT_SIZE(StepRoutines4, 0x10);

typedef struct StepRoutines5 {
    Callback steps[5];
} StepRoutines5;

ASSERT_SIZE(StepRoutines5, 0x14);

typedef struct StepRoutines6 {
    Callback steps[6];
} StepRoutines6;

ASSERT_SIZE(StepRoutines6, 0x18);

typedef struct StepRoutines7 {
    Callback steps[7];
} StepRoutines7;

ASSERT_SIZE(StepRoutines7, 0x1c);

typedef struct StepRoutines8 {
    Callback steps[8];
} StepRoutines8;

ASSERT_SIZE(StepRoutines8, 0x20);

typedef struct StepRoutines9 {
    Callback steps[9];
} StepRoutines9;

ASSERT_SIZE(StepRoutines9, 0x24);

typedef struct StepRoutines10 {
    Callback steps[10];
} StepRoutines10;

ASSERT_SIZE(StepRoutines10, 0x28);

typedef struct StepRoutines11 {
    Callback steps[11];
} StepRoutines11;

ASSERT_SIZE(StepRoutines11, 0x2c);

typedef struct StepRoutines12 {
    Callback steps[12];
} StepRoutines12;

ASSERT_SIZE(StepRoutines12, 0x30);

typedef struct StepRoutines16 {
    Callback steps[16];
} StepRoutines16;

ASSERT_SIZE(StepRoutines16, 0x40);

/* N mode routines a task indexes by its mode; copied to the stack like the step tables. */
typedef struct ModeRoutines3 {
    Callback modes[3];
} ModeRoutines3;

ASSERT_SIZE(ModeRoutines3, 0xc);

typedef struct ModeRoutines4 {
    Callback modes[4];
} ModeRoutines4;

ASSERT_SIZE(ModeRoutines4, 0x10);

typedef struct ModeRoutines5 {
    Callback modes[5];
} ModeRoutines5;

ASSERT_SIZE(ModeRoutines5, 0x14);

typedef struct ModeRoutines6 {
    Callback modes[6];
} ModeRoutines6;

ASSERT_SIZE(ModeRoutines6, 0x18);

#endif
