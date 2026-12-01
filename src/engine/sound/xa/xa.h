#ifndef OVERLAY_SOUND_XA_H
#define OVERLAY_SOUND_XA_H

#include "types.h"

void SND_XAStartStream(s32 key, s32 unused);
void SND_XAResolveStream(s32 stream_id);
void SND_XASetSyncResult(s32 intr, u8* result);
void SND_XAUpdate(void);
void SND_XAStateIdle(void);
void SND_XAStateSeek(void);
void SND_XAStateSeekResult(void);
void SND_XAStateRead(void);
void SND_XAStateReadProgress(void);
void SND_XAStateReadResult(void);
void SND_XAStatePause(void);
void SND_XAStatePauseResult(void);
void SND_XAStateWaitSync(void);
bool SND_XAIsShellOpen(void);
u8   SND_XAIsIdle(void);
void SND_SetCDVolume(u8 volume);
void SND_FadeCDVolume(s32 level);

#endif
