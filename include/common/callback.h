#ifndef COMMON_CALLBACK_H
#define COMMON_CALLBACK_H

#include "types.h"

/* Callback is the plain void(void) entry used by dispatch tables and engine registrations. */
typedef void (*Callback)(void);
typedef void (*SceneActorCallback)(void* entity, void* scene_flags);
typedef void (*ActorModeCallback)(void* actor);

/* N step handlers a task indexes by its step. A record, not a bare array: the dispatchers copy the
 * whole table to the stack before they index it, and an array gives no assignment that compiles to
 * that copy. */
typedef struct StepHandlers2 {
    Callback steps[2];
} StepHandlers2;

ASSERT_SIZE(StepHandlers2, 0x8);

typedef struct StepHandlers3 {
    Callback steps[3];
} StepHandlers3;

ASSERT_SIZE(StepHandlers3, 0xc);

typedef struct StepHandlers4 {
    Callback steps[4];
} StepHandlers4;

ASSERT_SIZE(StepHandlers4, 0x10);

typedef struct StepHandlers5 {
    Callback steps[5];
} StepHandlers5;

ASSERT_SIZE(StepHandlers5, 0x14);

typedef struct StepHandlers6 {
    Callback steps[6];
} StepHandlers6;

ASSERT_SIZE(StepHandlers6, 0x18);

typedef struct StepHandlers7 {
    Callback steps[7];
} StepHandlers7;

ASSERT_SIZE(StepHandlers7, 0x1c);

typedef struct StepHandlers8 {
    Callback steps[8];
} StepHandlers8;

ASSERT_SIZE(StepHandlers8, 0x20);

typedef struct StepHandlers9 {
    Callback steps[9];
} StepHandlers9;

ASSERT_SIZE(StepHandlers9, 0x24);

typedef struct StepHandlers10 {
    Callback steps[10];
} StepHandlers10;

ASSERT_SIZE(StepHandlers10, 0x28);

typedef struct StepHandlers11 {
    Callback steps[11];
} StepHandlers11;

ASSERT_SIZE(StepHandlers11, 0x2c);

typedef struct StepHandlers12 {
    Callback steps[12];
} StepHandlers12;

ASSERT_SIZE(StepHandlers12, 0x30);

typedef struct StepHandlers16 {
    Callback steps[16];
} StepHandlers16;

ASSERT_SIZE(StepHandlers16, 0x40);

/* N mode handlers a task indexes by its mode; copied to the stack like the step tables. */
typedef struct ModeHandlers3 {
    Callback modes[3];
} ModeHandlers3;

ASSERT_SIZE(ModeHandlers3, 0xc);

typedef struct ModeHandlers4 {
    Callback modes[4];
} ModeHandlers4;

ASSERT_SIZE(ModeHandlers4, 0x10);

typedef struct ModeHandlers5 {
    Callback modes[5];
} ModeHandlers5;

ASSERT_SIZE(ModeHandlers5, 0x14);

typedef struct ModeHandlers6 {
    Callback modes[6];
} ModeHandlers6;

ASSERT_SIZE(ModeHandlers6, 0x18);

#endif
