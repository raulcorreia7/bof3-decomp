#ifndef OVERLAY_SYS_BOOT_H
#define OVERLAY_SYS_BOOT_H

#include "types.h"
#include "common/callback.h"

struct GfxFrame;
void        SYS_StartLogo(void);
void        SYS_UpdateKeyState(void);
void        SYS_PrepareFrame(void);
void        SYS_LinkOT(void);
void        SYS_CaptureDrawTime(void);
extern void SYS_InitCard(void);
void        SYS_ThreadStopAll(void);
extern void SYS_ShowException(void);
void        SYS_ThreadInit(void);
void        SYS_ThreadRun(void);
void        SYS_ThreadRegister(s32 thread_index, Callback callback);
void        SYS_ThreadWait(u16 countdown);
void        SYS_ThreadExit(void);
void        SYS_ThreadClose(s32 thread_index);
extern void SYS_ThreadReplace(Callback entry);

void SYS_ClearCurrentThread(void);
void SYS_Main(void);
void SYS_InitRuntime(void);
void SYS_InitHardware(void);
void SYS_InitDisplay(void);
void SYS_ResetDisplayFrame(struct GfxFrame* frame);

#endif
