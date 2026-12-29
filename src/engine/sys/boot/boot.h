#ifndef OVERLAY_SYS_BOOT_H
#define OVERLAY_SYS_BOOT_H

#include "types.h"
#include "common/callback.h"
#include "platform/mem.h"
#include "platform/port.h"

/* The kernel points to the current process slot, which holds a guest TCB address. */
PORT_HELPER static inline void* SYS_ExceptionFrame(void) {
    const u8* kernel = KERNEL_RAM(0x08);
    const u8* slot;
    u32       address;
    if (!kernel) {
        return NULL;
    }
    address = Port_ReadLE32(kernel);
    slot    = address ? MEM_PTR(const u8, address) : NULL;
    if (!slot) {
        return NULL;
    }
    address = Port_ReadLE32(slot);
    return address ? MEM_PTR(void, address) : NULL;
}

struct GfxFrame;
/* func_8014B854 */
void        SYS_ThreadRegister(s32 thread_index, Callback callback);
/* func_8014B87C */
void        SYS_ThreadWait(u16 countdown);
/* func_8014B8B0 */
void        SYS_ThreadExit(void);
/* func_8014B954 */
extern void SYS_ThreadReplace(Callback entry);

/* func_8014BA04 */
void SYS_ClearCurrentThread(void);
void SYS_Main(void);

#endif
