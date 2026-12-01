#ifndef OVERLAY_SOUND_SOUND_H
#define OVERLAY_SOUND_SOUND_H

#include "types.h"
/* The executable's sound functions, in address order. */
void        SND_Init(void);
extern void SND_Start(void);
void        SND_Exit(void);

void        SND_VoiceDecreaseTargetVolume(s32 slot, s32 amount);
void        SND_StartVolumeSweep(s32 voice);
void        SND_SeqPlay(u16 sep_slot, s32 sequence, s32 left_volume, s32 right_volume);
void        SND_SeqStop(s32 group, s16 sequence);
void        SND_SeqSetVolume(s32 group, s16 sequence, s16 left_volume, s16 right_volume);
void        SND_SeqFadeIn(s32 group, s16 sequence, s16 volume, s32 time);
void        SND_StartDecrescendo(s32 group, s16 sequence, s16 volume, s32 time);
void        SND_SeqFadeOut(u32 effect_group, s32 effect_id, s32 cue_level, s32 cue_shape);
void        SND_SeqStopAll(void);
bool        SND_VoiceTestEffectsBusy(u8* out_index, u8* out_seq);
extern void SND_SEQueueSelection(s32 se_id);
void        SND_SEQueueVolume(s32 se_id, s32 left_index, s32 right_index);
void        SND_SEPlay(u16 se_id);
void        SND_SEReadBank0(void);
void        SND_SEReadBank1(void);
void        SND_SEReadBank2(void);
void        SND_SEReadBank3(void);
void        SND_SEReadBank4(void);
void        SND_SEReadBank5(void);
void        SND_SEReadBank6(void);
extern void func_80161454(u32 index);
void        SND_SetBankLayout(u32 layout);
void        SND_BGMStart(u8 bgm_id, u8 cue_level, u8 cue_shape);
bool        SND_BGMRequest(s32 bgm_id);
void        SND_BGMPlay(s32 selection_id, s32 cue_level, s32 cue_shape);
void        SND_BGMFadeOut(u8 selection_id, s32 cue_level, s32 cue_shape);
void        SND_BGMPause(s32 cue_id);
void        SND_BGMResume(s32 cue_id);
void        SND_SeqInstallFuncs(void);
void        SND_VoiceUpdateStatus(void);

#endif
