#ifndef SYS_DISPATCH_H
#define SYS_DISPATCH_H

#include "sys/task.h"

/* Run the handler that the byte `member` of a task record (mode, step, sub_step or variant) selects. */
#define SYS_DISPATCH_TASK(handlers, member, work) ((void (**)(void))(handlers))[((u8*)(work))[DECOMP_OFFSETOF(TaskBytes, member)]]()

/* Run the handler a byte value selects out of a callback table. The index keeps
 * its own type: a signed scenario mode byte loads with lb, an unsigned step
 * byte with lbu. */
#define SYS_DISPATCH_BYTE(handlers, byte)         ((Callback*)(handlers))[(byte)]()

/* SYS_DISPATCH_BYTE as one block; FAKE: the index shift of a call at function entry stays after the ra store (84.46% without, 99.85% with). */
#define SYS_DISPATCH_INDEX(handlers, index) \
    do {                                    \
        SYS_DISPATCH_BYTE(handlers, index); \
    } while (0)

#endif
