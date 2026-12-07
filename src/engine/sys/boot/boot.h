#ifndef OVERLAY_SYS_BOOT_H
#define OVERLAY_SYS_BOOT_H

#include "types.h"
#include "common/callback.h"

struct GfxFrame;
/* func_8014AFC0 */
void        SYS_UpdateKeyState(void);
/* func_8014B73C */
void        SYS_ThreadRun(void);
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
