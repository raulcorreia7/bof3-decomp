#ifndef COMMON_CALLBACK_H
#define COMMON_CALLBACK_H

#include "types.h"

/* Callback is the plain void(void) entry of engine registrations; dispatch tables hold GuestCallback cells (types.h).
 * A table of another signature holds its <Role>Cell cells. */
typedef void (*Callback)(void);
typedef void (*SceneActorCallback)(void* entity, void* scene_flags);
typedef GUEST_CELL_OF(SceneActorCallback) SceneActorCell;
typedef void (*ActorModeCallback)(void* actor);
typedef GUEST_CELL_OF(ActorModeCallback) ActorModeCell;
ASSERT_PSX_SIZE(Callback, 4);
ASSERT_PSX_SIZE(ActorModeCallback, 4);

/* Fixed-size callback dispatch tables copied onto the stack by retail handlers. */
typedef struct StepHandlers3 {
    GuestCallback steps[3];
} StepHandlers3;

ASSERT_SIZE(StepHandlers3, 0x0C);

typedef struct StepHandlers4 {
    GuestCallback steps[4];
} StepHandlers4;

ASSERT_SIZE(StepHandlers4, 0x10);

typedef struct StepHandlers5 {
    GuestCallback steps[5];
} StepHandlers5;

ASSERT_SIZE(StepHandlers5, 0x14);

typedef struct StepHandlers6 {
    GuestCallback steps[6];
} StepHandlers6;

ASSERT_SIZE(StepHandlers6, 0x18);

typedef struct StepHandlers8 {
    GuestCallback steps[8];
} StepHandlers8;

ASSERT_SIZE(StepHandlers8, 0x20);

typedef struct StepHandlers16 {
    GuestCallback steps[16];
} StepHandlers16;

ASSERT_SIZE(StepHandlers16, 0x40);

typedef struct ModeHandlers3 {
    GuestCallback modes[3];
} ModeHandlers3;

ASSERT_SIZE(ModeHandlers3, 0x0C);

typedef struct ModeHandlers4 {
    GuestCallback modes[4];
} ModeHandlers4;

ASSERT_SIZE(ModeHandlers4, 0x10);

typedef struct ModeHandlers6 {
    GuestCallback modes[6];
} ModeHandlers6;

ASSERT_SIZE(ModeHandlers6, 0x18);

typedef struct ModeHandlers8 {
    GuestCallback modes[8];
} ModeHandlers8;

ASSERT_SIZE(ModeHandlers8, 0x20);

typedef struct ModeHandlers10 {
    GuestCallback modes[10];
} ModeHandlers10;

ASSERT_SIZE(ModeHandlers10, 0x28);

typedef struct CallbackHandlers9 {
    GuestCallback handlers[9];
} CallbackHandlers9;

ASSERT_SIZE(CallbackHandlers9, 0x24);

#endif
