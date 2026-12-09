#ifndef SYS_DISPATCH_H
#define SYS_DISPATCH_H

#include "sys/task.h"

/* Run the handler that the byte `member` of a task record (mode, step, sub_step or variant) selects. */
#define SYS_DISPATCH_TASK(handlers, member, work) (handlers)[((u8*)(work))[DECOMP_OFFSETOF(TaskBytes, member)]]()

/* Run the handler a byte value selects out of a callback table. The index keeps
 * its own type: a signed scenario mode byte loads with lb, an unsigned step
 * byte with lbu. */
#define SYS_DISPATCH_BYTE(handlers, byte)         (handlers)[(byte)]()

/* The same two dispatches through a handler table of GuestCallback cells. */
#define SYS_DISPATCH_TASK_CELL(handlers, member, work)                          \
    CALL_GUEST((handlers)[((u8*)(work))[DECOMP_OFFSETOF(TaskBytes, member)]])()
#define SYS_DISPATCH_BYTE_CELL(handlers, byte) CALL_GUEST((handlers)[(byte)])()

#endif
