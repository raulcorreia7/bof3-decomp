#ifndef SYS_DISPATCH_H
#define SYS_DISPATCH_H

#include "sys/task.h"

/* Run the handler that the byte `member` of a task record (mode, step, sub_step or variant) selects. */
#define SYS_DISPATCH_TASK(handlers, member, work) SYS_DISPATCH_TASK_FROM(handlers, 0, member, work)
#define SYS_DISPATCH_TASK_FROM(handlers, first, member, work)                                  \
    SYS_DISPATCH_BYTE_FROM(handlers, first, ((u8*)(work))[DECOMP_OFFSETOF(TaskBytes, member)])

/* Run the handler a byte value selects out of a callback table. The index keeps
 * its own type: a signed scenario mode byte loads with lb, an unsigned step
 * byte with lbu. Native builds skip a NULL handler instead of calling through
 * address 0 (retail leaves reserved steps empty). */
#define SYS_DISPATCH_BYTE(handlers, byte) SYS_DISPATCH_BYTE_FROM(handlers, 0, byte)

/* A step table can follow the mode handlers in the same array. Count the remaining entries before the array decays. */
#define SYS_DISPATCH_BYTE_FROM(handlers, first, byte)                                                    \
    SYS_DISPATCH_CHECKED((handlers) + (first), sizeof(handlers) / sizeof((handlers)[0]) - (first), byte)

#endif
