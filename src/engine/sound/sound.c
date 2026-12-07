#include "engine/slus/slus.h"
#include "menu/save_data.h"

static void SND_SeqInstallFuncs(void);

/* func_8015CD00 */
MATCH void SND_Init(void) {
    unsigned long* voice;

    SsInit();
    SsSetTableSize((s8*)D_80148A50, 2, 4);
    SsSetTickMode(SS_TICK60);
    SsUtSetReverbType(SS_REV_TYPE_ROOM);
    SsUtReverbOn();
    SsSetAutoKeyOffMode(0);
    SsSetReservedVoice(0x10);
    g_SndVABIds[1]             = 1;
    g_SndVABIds[2]             = 2;
    g_SndVABIds[3]             = 3;
    g_SndVABIds[4]             = 4;
    g_SndVABIds[5]             = 5;
    g_SndVABIds[6]             = 6;
    g_SndVABIds[0]             = 0;
    g_SelectionEffectVoices[0] = -1;
    g_SelectionEffectVoices[1] = -1;
    g_SelectionEffectVoices[2] = -1;
    g_SelectionEffectVoices[3] = -1;
    g_SelectionEffectVoices[4] = -1;
    g_SelectionEffectVoices[5] = -1;
    g_SelectionEffectVoices[6] = -1;
    SND_SeqInstallFuncs();
    D_8018B410                          = 0xFFFF;
    D_8018B414                          = 3;
    D_80148A04                          = 0x7FF;
    D_80148A06                          = 0x7FF;
    D_8018B418                          = 0x7FF;
    D_8018B41A                          = 0x7FF;
    voice                               = &g_SndReservedVoiceAttr.voice;
    *voice                              = (SPU_16CH | SPU_17CH | SPU_18CH | SPU_19CH | SPU_20CH | SPU_21CH | SPU_22CH | SPU_23CH);
    g_SndReservedVoiceAttr.mask         = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    D_80148A0C                          = 0x3FFF;
    D_80148A0E                          = 0x3FFF;
    g_SndReservedVoiceAttr.volume.left  = 0x3FFF;
    g_SndReservedVoiceAttr.volume.right = 0x3FFF;
    SpuSetVoiceAttr(&g_SndReservedVoiceAttr);
}

/* Starts the sound system, sets master volume to 0x7F, enables the serial attribute, and sets serial volume to 0x6E on both channels. */
/* func_8015CE70 */
MATCH void SND_Start(void) {
    SsStart2();
    SsSetMVol(0x7F, 0x7F);
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
    SsSetSerialVol(SS_SERIAL_A, 0x6E, 0x6E);
}

/* Releases the sound system. */
/* func_8015CEBC */
MATCH void SND_Exit(void) {
    SsUtAllKeyOff(0);
    SsVabClose(g_SndVABIds[0]);
    SsVabClose(g_SndVABIds[1]);
    SsVabClose(g_SndVABIds[2]);
    SsVabClose(g_SndVABIds[3]);
    SsVabClose(g_SndVABIds[4]);
    SsVabClose(g_SndVABIds[5]);
    SsVabClose(g_SndVABIds[6]);
    if (g_SelectionEffectVoices[0] != -1) {
        SsSepClose(g_SelectionEffectVoices[0]);
    }
    if (g_SelectionEffectVoices[1] != -1) {
        SsSepClose(g_SelectionEffectVoices[1]);
    }
    if (g_SelectionEffectVoices[2] != -1) {
        SsSepClose(g_SelectionEffectVoices[2]);
    }
    if (g_SelectionEffectVoices[3] != -1) {
        SsSepClose(g_SelectionEffectVoices[3]);
    }
    if (g_SelectionEffectVoices[4] != -1) {
        SsSepClose(g_SelectionEffectVoices[4]);
    }
    if (g_SelectionEffectVoices[5] != -1) {
        SsSepClose(g_SelectionEffectVoices[5]);
    }
    if (g_SelectionEffectVoices[6] != -1) {
        SsSepClose(g_SelectionEffectVoices[6]);
    }
    SsUtReverbOff();
    SsUtSetReverbType(SS_REV_TYPE_OFF);
    SsUtSetReverbDepth(0, 0);
    SsEnd();
    SND_QuitSPU();
}

/* Polls the key-on status of every SPU voice 0..0x17 through SpuGetKeyStatus and stores each result in the g_SndVoiceStatus table. */
/* func_8015D044 */
MATCH void SND_VoiceUpdateStatus(void) {
    u8 i;

    for (i = 0; i < 24; i++) {
        g_SndVoiceStatus[i] = SpuGetKeyStatus(SPU_KEYCH(i));
    }
}

/* Adds amount to the indexed D_80148FE0 byte, resetting it at 0x7F. */
MATCH void func_8015D0B8(s32 slot, s32 amount) {
    u32 index;
    s8  value;

    index             = slot & HALF_MASK;
    value             = D_80148FE0[index] + amount;
    D_80148FE0[index] = value;
    if (value >= 0x7F) {
        D_80148FE0[index] = 0;
    }
}

/* Subtracts amount from the indexed g_SndVoiceTargetVolume byte, clamping it at zero. */
/* func_8015D104 */
MATCH void SND_VoiceDecreaseTargetVolume(s32 slot, s32 amount) {
    u32 index;
    s8  volume;

    index                         = slot & HALF_MASK;
    volume                        = g_SndVoiceTargetVolume[index] - amount;
    g_SndVoiceTargetVolume[index] = volume;
    if (volume <= 0) {
        g_SndVoiceTargetVolume[index] = 0;
    }
}

/* Subtracts amount from the voice's pan position and derives its clamped target pan from it. */
/* func_8015D148 */
MATCH void SND_VoicePanLower(s32 voice, s32 amount) {
    u32  index;
    u16* target_pan_slot;
    s16  position;
    s16  target_pan;

    index                        = voice & HALF_MASK;
    position                     = g_SndVoicePanPosition[index] - amount;
    g_SndVoicePanPosition[index] = position;
    target_pan_slot              = &g_SndVoiceTargetPan[index];
    target_pan                   = 0x7F - (position - 0x20) / 2;
    *target_pan_slot             = target_pan;
    if (target_pan >= 127) {
        *target_pan_slot = 0;
    }
}

/* Adds amount to the voice's pan position and derives its clamped target pan from it. */
/* func_8015D1BC */
MATCH void SND_VoicePanRaise(s32 voice, s32 amount) {
    u32  index;
    u16* target_pan_slot;
    s16  position;
    s16  target_pan;

    index                        = voice & HALF_MASK;
    position                     = g_SndVoicePanPosition[index] + amount;
    g_SndVoicePanPosition[index] = position;
    target_pan_slot              = &g_SndVoiceTargetPan[index];
    target_pan                   = 0x7F - (position - 0x20) / 2;
    *target_pan_slot             = target_pan;
    if (target_pan <= 0) {
        *target_pan_slot = 0;
    }
}

/* Starts a volume sweep on the voice from the current level in g_SndVoiceVolume to the target level in g_SndVoiceTargetVolume. */
/* func_8015D228 */
MATCH void SND_StartVolumeSweep(s32 voice) {
    u16 index;

    index = voice;
    SsUtAutoVol(index, g_SndVoiceVolume[index], (s8)g_SndVoiceTargetVolume[index], 1);
    g_SndVoiceVolume[index] = g_SndVoiceTargetVolume[index];
}

/* Starts a pan sweep on the voice from its pan to its target pan, then records the target as its pan. */
/* func_8015D290 */
MATCH void SND_StartPanSweep(s32 voice) {
    u16 index;

    index = voice;
    SsUtAutoPan(index, g_SndVoicePan[index], g_SndVoiceTargetPan[index], 1);
    g_SndVoicePan[index] = g_SndVoiceTargetPan[index];
}

/* Stops the effect voice that the sep_slot's entry in g_SelectionEffectVoices names. */
/* func_8015D300 */
MATCH void SND_SeqPlay(u16 sep_slot, s32 sequence, s32 left_volume, s32 right_volume) {
    s16 seq;

    seq = sequence;
    SsSepStop(g_SelectionEffectVoices[sep_slot], seq);
    if (D_80144954 == 0u) {
        D_8018B418 = 0x1FFF;
        D_8018B41A = 0x1FFF;
        SsSepSetVol(g_SelectionEffectVoices[sep_slot], seq, left_volume, right_volume);
    } else {
        SsSepSetVol(g_SelectionEffectVoices[sep_slot], seq, 0, 0);
    }
    SsSepPlay(g_SelectionEffectVoices[sep_slot], seq, SSPLAY_PLAY, 1);
}

/* Resolves the effect group's entry in the s8 table at g_SelectionEffectVoices and forwards it, with the caller's effect id, to SsSepStop. */
/* func_8015D404 */
MATCH void SND_SeqStop(s32 group, s16 sequence) {
    SsSepStop(g_SelectionEffectVoices[group & HALF_MASK], sequence);
}

/* Refreshes the SsSepVol pair from the paused stream state and forwards the caller's byte-selected volume entry to SsSepSetVol. */
/* func_8015D438 */
MATCH void SND_SeqSetVolume(s32 group, s16 sequence, s16 left_volume, s16 right_volume) {
    u16 vA;
    u16 vB;

    vA         = D_80148A04;
    vB         = D_80148A06;
    D_8018B418 = vA;
    D_8018B41A = vB;
    SsSepSetVol(g_SelectionEffectVoices[group & HALF_MASK], sequence, left_volume, right_volume);
}

/* Starts the effect group's crescendo: while D_80144954 is clear it pins the SsSepVol pair to 0x7FF and forwards the group's s8 separator id with the caller's cue arguments to SsSepSetCrescendo. */
/* func_8015D49C */
MATCH void SND_SeqFadeIn(s32 group, s16 sequence, s16 volume, s32 time) {
    if (D_80144954 != 0) {
        return;
    }
    D_8018B418 = 0x7FF;
    D_8018B41A = 0x7FF;
    SsSepSetCrescendo(g_SelectionEffectVoices[group & HALF_MASK], sequence, volume, time);
}

/* Starts the effect group's decrescendo: while D_80144954 is clear it pins the SsSepVol pair to 0x3FF and forwards the group's s8 separator id with the caller's cue arguments to SsSepSetDecrescendo. */
/* func_8015D4F8 */
MATCH void SND_StartDecrescendo(s32 group, s16 sequence, s16 volume, s32 time) {
    if (D_80144954 != 0) {
        return;
    }
    D_8018B418 = 0x3FF;
    D_8018B41A = 0x3FF;
    SsSepSetDecrescendo(g_SelectionEffectVoices[group & HALF_MASK], sequence, volume, time);
}

/* Ducks the selection effect. */
/* func_8015D554 */
MATCH void SND_SeqFadeOut(u32 effect_group, s32 effect_id, s32 cue_level, s32 cue_shape) {
    if (D_80144954 == 0) {
        D_8018B418 = 0x1F;
        D_8018B41A = 0x1F;
        SsSepSetDecrescendo(g_SelectionEffectVoices[effect_group & HALF_MASK], effect_id, cue_level, cue_shape);
        SsSepStop(g_SelectionEffectVoices[effect_group & HALF_MASK], effect_id);
    }
}

/* Stops every voice of every live selection effect. */
/* func_8015D5D8 */
MATCH void SND_SeqStopAll(void) {
    u8 i;
    u8 j;

    for (i = 0; i < 5; i++) {
        if (g_SelectionEffectVoices[i] != -1) {
            for (j = 0; j < 4; j++) {
                SND_SeqStop(i, j);
            }
        }
    }
}

/* Returns 1 when no effect voice is free; otherwise returns 0 and writes the first entry with a bound sep id whose seq slot reports end-of-sequence back as (entry index, seq). */
/* func_8015D660 */
MATCH bool SND_VoiceTestEffectsBusy(u8* out_index, u8* out_seq) {
    s32 i;
    s32 j;
    s16 eos;
    s8  sep;

    for (i = 0; (i & BYTE_MASK) == 0; i++) {
        for (j = 0; (j & BYTE_MASK) < 4U; j++) {
            sep = g_SelectionEffectVoices[i & BYTE_MASK];
            if (sep != -1) {
                eos = SsIsEos(sep, j & BYTE_MASK);
                if (eos != 0) {
                    *out_index = i;
                    *out_seq   = j;
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Marks the keyed voice of each of the four SE layers free (-1), queues SE se_id through SND_SEPlay (which keys the voices on), then packs the voice numbers' low five bits into the work record's state word at +0x70 (bits 8, 13, 18, 23) and sets ACTOR_FLAG_SELECTION_EFFECT in its flag byte. */
/* FAKE: retail accesses the word at +0x70 whole; the member is the byte the entity rows use. */
/* func_8015D71C */
MATCH void SND_SEQueueSelection(s32 se_id) {
    u32    packed;
    Actor* work;

    g_SndSELayer0KeyedVoice = -1;
    g_SndSELayer1KeyedVoice = -1;
    g_SndSELayer2KeyedVoice = -1;
    g_SndSELayer3KeyedVoice = -1;
    SND_SEPlay(se_id);
    packed = ((u8)g_SndSELayer0KeyedVoice & 0x1F) << 8;
    packed |= ((u8)g_SndSELayer1KeyedVoice & 0x1F) << 13;
    packed |= ((u8)g_SndSELayer2KeyedVoice & 0x1F) << 18;
    packed |= ((u8)g_SndSELayer3KeyedVoice & 0x1F) << 23;
    work                  = SELF(Actor);
    work->voice_flags.raw = work->voice_flags.raw | packed;
    work->header.flags    = (work->header.flags | ACTOR_FLAG_SELECTION_EFFECT);
}

/* Latches the g_SndVolumeLevels u16 level-table entries at left_index and right_index into the volume cells g_SndSEVolumeL (volL) and g_SndSEVolumeR (volR) that SND_SEPlay forwards to SsUtSetDetVVol. */
/* func_8015D7C8 */
MATCH void SND_SEQueueVolume(s32 se_id, s32 left_index, s32 right_index) {
    g_SndSEVolumeL = g_SndVolumeLevels[left_index & HALF_MASK];
    g_SndSEVolumeR = g_SndVolumeLevels[right_index & HALF_MASK];
    SND_SEPlay(se_id & HALF_MASK);
}

#include "engine/actor/task/actor_play_cue_by_distance.c"
#include "engine/sound/se/snd_se_queue_proximity.c"

/* Dispatches an SE's bank and record, updates interpolated channel values, and keys the requested SPU voices. */
/* func_8015DF18 */
MATCH void SND_SEPlay(u16 se_id) {
    s32 scaled;
    s32 next;

    g_SndSEBank   = EMI_SE_ID_BANK(se_id);
    g_SndSERecord = EMI_SE_ID_INDEX(se_id);
    ((void (*)(void))g_SndSEReaders[EMI_SE_ID_BANK(se_id)])();

    if (g_SndSEUseVolume == 0x80) {
        switch (g_SndSELayers) {
            case 3:
                scaled = g_SndSELayer3VolumeL * (g_SndSEUseVolume - g_SndSELayer3Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer3VolumeR * g_SndSELayer3Pan;
                g_SndSELayer3VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer3VolumeR = next >> 7;
                /* fall through */
            case 2:
                scaled = g_SndSELayer2VolumeL * (0x80 - g_SndSELayer2Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer2VolumeR * g_SndSELayer2Pan;
                g_SndSELayer2VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer2VolumeR = next >> 7;
                /* fall through */
            case 1:
                scaled = g_SndSELayer1VolumeL * (0x80 - g_SndSELayer1Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer1VolumeR * g_SndSELayer1Pan;
                g_SndSELayer1VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer1VolumeR = next >> 7;
                /* fall through */
            case 0:
                scaled = g_SndSELayer0VolumeL * (0x80 - g_SndSELayer0Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer0VolumeR * g_SndSELayer0Pan;
                g_SndSELayer0VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer0VolumeR = next >> 7;
                break;
        }

        if ((se_id & 0xF000) == 0) {
            g_SndSEVolumeL = 0x17FF;
            g_SndSEVolumeR = 0x17FF;
        }
    }

    if (D_8018232A == 0) {
        if (g_SndSELayers == 1) {
            goto initial_mode1;
        } else if (g_SndSELayers < 2) {
            if (g_SndSELayers == 0) {
                goto initial_mode0;
            }
            return;
        } else if (g_SndSELayers == 2) {
            goto initial_mode2;
        } else if (g_SndSELayers != 3) {
            return;
        }
        g_SndSELayer3KeyedVoice =
            SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVABId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note, g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode2:
        g_SndSELayer2KeyedVoice =
            SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVABId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note, g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode1:
        g_SndSELayer1KeyedVoice =
            SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVABId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note, g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode0:
        g_SndSELayer0KeyedVoice =
            SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVABId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note, g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
        D_8018232A           = -1;
        g_SndSELastVoice     = g_SndSELayer0SPUVoice;
        g_SndSELastRetrigger = g_SndSERetrigger;
        goto queue_done;
    } else {
        if (g_SndSELastVoice != g_SndSELayer0SPUVoice) {
            if (g_SndSELayers == 1) {
                goto queue_standard1;
            }
            if (g_SndSELayers < 2) {
                goto queue_standard_low;
            }
            goto queue_standard23;
        }
        if (g_SndSELastRetrigger > g_SndSERetrigger) {
            goto queue_array_guard;
        }
        switch (g_SndSELayers) {
            case 3:
                goto queue_special3;
            case 2:
                goto queue_special2;
            case 1:
                goto queue_special1;
            case 0:
                goto queue_special0;
            default:
                return;
        }
    }

queue_special3:
    g_SndSELayer3KeyedVoice =
        SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVABId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note, g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special2:
    g_SndSELayer2KeyedVoice =
        SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVABId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note, g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special1:
    g_SndSELayer1KeyedVoice =
        SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVABId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note, g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special0:
    g_SndSELayer0KeyedVoice =
        SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVABId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note, g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeR, g_SndSEVolumeR);
    }
    goto queue_update;

queue_array_guard:
    if (g_SndVoiceStatus[g_SndSELastVoice] != 0) {
        return;
    }
    if (g_SndSELayers == 1) {
        goto queue_standard1;
    }
    if (g_SndSELayers >= 2) {
        goto queue_standard23;
    }
    if (g_SndSELayers == 0) {
        goto queue_standard0;
    }
    return;

    /* A duplicate of the array-guard mode-0 tail: deleting it moves the shared tail and breaks the match. */
queue_standard_low:
    if (g_SndSELayers == 0) {
        goto queue_standard0;
    }
    return;

queue_standard23:
    if (g_SndSELayers != 2) {
        if (g_SndSELayers != 3) {
            return;
        }
        g_SndSELayer3KeyedVoice =
            SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVABId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note, g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    }
    g_SndSELayer2KeyedVoice =
        SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVABId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note, g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard1:
    g_SndSELayer1KeyedVoice =
        SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVABId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note, g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard0:
    g_SndSELayer0KeyedVoice =
        SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVABId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note, g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_update:
    g_SndSELastVoice     = g_SndSELayer0SPUVoice;
    g_SndSELastRetrigger = g_SndSERetrigger;
queue_done:
}

/* Bank 0's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015E994 */
MATCH void SND_SEReadBank0(void) {
    SLUS_READ_BANK_SE(0, g_SndBankSE[0], g_SndBankHeaders[0]);
}

/* Bank 1's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015EFAC */
MATCH void SND_SEReadBank1(void) {
    SLUS_READ_BANK_SE_HEAD(1, g_SndBankSE[1], g_SndBankHeaders[1])
    if (g_SndSEAliasBank != 0) {
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;
        switch (g_SndSEVABId) {
            SLUS_SE_ALIAS_ARM(2, g_SndBankHeaders[2], g_SndBankSE[2])
            SLUS_SE_ALIAS_ARM(3, g_SndBankHeaders[3], g_SndBankSE[3])
            SLUS_SE_ALIAS_ARM(4, g_SndBankHeaders[4], g_SndBankSE[4])
        }
    }
}

/* Bank 2's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015F5C8 */
MATCH void SND_SEReadBank2(void) {
    SLUS_READ_BANK_SE_HEAD(2, g_SndBankSE[2], g_SndBankHeaders[2])
    if (g_SndSEAliasBank != 0) {
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;
        switch (g_SndSEVABId) {
            SLUS_SE_ALIAS_ARM(1, g_SndBankHeaders[1], g_SndBankSE[1])
            SLUS_SE_ALIAS_ARM(3, g_SndBankHeaders[3], g_SndBankSE[3])
            SLUS_SE_ALIAS_ARM(4, g_SndBankHeaders[4], g_SndBankSE[4])
        }
    }
}

/* Bank 3's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015FBE4 */
MATCH void SND_SEReadBank3(void) {
    SLUS_READ_BANK_SE_HEAD(3, g_SndBankSE[3], g_SndBankHeaders[3])
    if (g_SndSEAliasBank != 0) {
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;
        switch (g_SndSEVABId) {
            SLUS_SE_ALIAS_ARM(1, g_SndBankHeaders[1], g_SndBankSE[1])
            SLUS_SE_ALIAS_ARM(2, g_SndBankHeaders[2], g_SndBankSE[2])
            SLUS_SE_ALIAS_ARM(4, g_SndBankHeaders[4], g_SndBankSE[4])
        }
    }
}

/* Bank 4's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_80160200 */
MATCH void SND_SEReadBank4(void) {
    SLUS_READ_BANK_SE(4, g_SndBankSE[4], g_SndBankHeaders[4]);
}

/* Bank 5's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8016081C */
MATCH void SND_SEReadBank5(void) {
    SLUS_READ_BANK_SE(5, g_SndBankSE[5], g_SndBankHeaders[5]);
}

/* Bank 6's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_80160E38 */
MATCH void SND_SEReadBank6(void) {
    SLUS_READ_BANK_SE(6, g_SndBankSE[6], g_SndBankHeaders[6]);
}

MATCH void func_80161454(u32 index) {
    SpuVoiceAttr voice;
    VECTOR       unused_vector; /* Separate 16-byte slot after the voice attributes. */

    s16 temp0;
    s16 temp1;
    s16 val0;
    s16 val1;
    s32 a1;
    s32 val3;
    s32 q;
    s32 temp2;
    s32 temp3;
    u8  temp4;
    /* FAKE: The counter pin keeps retail's s1 assignment. */
    FAKE_REG(u8, val4, "s1");
    s32    val5;
    s32    val6;
    u32    temp5;
    u8     pan;
    u32    val8;
    Actor* work;

    val3 = 0;
    if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        work  = SELF(Actor);
        temp0 = work->screen_y;
        val0  = (temp0 + 0x40) * 0x2C;
        if (temp0 < -0x40) {
            val0 = 0;
        }
        if (temp0 >= 0x131) {
            val0 = 0x3FFF;
        }
        val1 = val0;
        if (g_SndMono == 0) {
            temp1 = (s16)work->screen_x;
            pan   = (temp1 + 40) / 4;
            if (temp1 < -40) {
                pan = 0;
            }
            if (temp1 >= 361) {
                pan = 100;
            }
            val1 = (val1 * pan) / PERCENT_FULL;
            val0 = (val0 * (PERCENT_FULL - pan)) / PERCENT_FULL;
        }
    } else {
        temp2 = (s32)(SELF(Actor)->pos.x.fixed - g_AreaCamera.scroll_x.fixed) >> 0xC;
        temp3 = (s32)(SELF(Actor)->pos.y.fixed - g_AreaCamera.scroll_y.fixed) >> 0xC;
        temp5 = ((u32)csqrt((temp2 * temp2) + (temp3 * temp3)) >> 4) * 0xA;
        if (temp5 >= 0x37FFU) {
            val1 = 0;
            val0 = 0;
        } else {
            val1 = 0x37FF - temp5;
            val0 = val1;
        }
        if (g_SndMono == 0) {
            a1 = (s16)SELF(Actor)->screen_x - 0xA0;
            if (a1 < 0) {
                q = (a1 * (s16)val1) / 480;
                q = ABS(q);
                if (q < (s16)val1) {
                    val1 = val1 - (ABS(a1) * (s16)val1) / 480;
                } else {
                    val1 = 0;
                }
            } else {
                q = (a1 * (s16)val0) / 480;
                if (q < (s16)val0) {
                    val0 = val0 - q;
                } else {
                    val0 = 0;
                }
            }
        }
    }
    val4 = 8;
    if (((s32)SELF(Actor)->voice_flags.raw & 0x0FFFFF00) == 0x0FFFFF00) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SELECTION_EFFECT;
        SELF(Actor)->voice_flags.raw &= 0xF00000FF;
        return;
    }
    do {
        q     = ((s32)SELF(Actor)->voice_flags.raw >> val4) & 0x1F;
        temp4 = q;
        if (q != 0x1F) {
            val8 = SPU_KEYCH(temp4);
            if (SpuGetKeyStatus(val8) == SPU_OFF) {
                SELF(Actor)->voice_flags.raw |= 0x1F << val4;
            } else {
                val3 |= val8;
            }
        }
        val4 += 5;
    } while (val4 < 0x18U);
    voice.voice        = val3;
    voice.mask         = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    voice.volume.left  = val0;
    voice.volume.right = val1;
    SpuSetVoiceAttr(&voice);
}

/* Lays out the seven sound banks of one layout row (0x1C bytes: header size, sequence size and SPU address per bank): the banks follow one another from the sound heap base. */
/* func_80161808 */
MATCH void SND_SetBankLayout(u32 layout) {
    s32 off;
    /* FAKE: pin keeps the accumulator in v1. */
    FAKE_REG(s32, v, "v1");
    /* FAKE: pin keeps the width in a0. */
    FAKE_REG(s32, w, "a0");
    u8* layer2;
    s32 size;
    /* FAKE: pin keeps the end offset in t0. */
    FAKE_REG(s32, end, "t0");
    /* FAKE: pin keeps the next index in a2. */
    FAKE_REG(s32, next, "a2");
    /* FAKE: pin keeps the last index in a3. */
    FAKE_REG(s32, last, "a3");

    s32 heap_base             = 0x8011A000;
    off                       = (layout & BYTE_MASK) * (SND_BANK_COUNT * sizeof(u32));
    g_EmiBanks[0].vab_id      = 0;
    v                         = FIELD(s32, g_SndBankHeaderSize, off);
    layer2                    = D_8014871C;
    g_SndBank0Header          = heap_base;
    ((u32*)g_EmiBankLinks)[0] = heap_base;
    v += heap_base;
    g_EmiBank0SequenceBuffer[0] = v;
    w                           = FIELD(s32, g_SndBankSPUAddress, off);
    g_EmiBank0SERecords         = g_SndBankSE;
    g_SndBank0Sequence          = v;
    g_EmiBank1VABId             = 1;
    g_EmiBanks[0].spu_address   = w;
    size                        = FIELD(s32, g_SndBankSequenceSize, off);
    w                           = FIELD(s32, g_SndBankHeaderSize, off + 4);
    v += size;
    w                        = v + w;
    g_SndBank1Header         = v;
    g_EmiBank1SequenceBuffer = w;
    g_EmiBank1VABHeader      = v;
    v                        = FIELD(s32, g_SndBankSPUAddress, off + 4);
    g_EmiBank1SERecords      = layer2;
    g_SndBank1Sequence       = w;
    g_EmiBank2VABId          = 2;
    g_EmiBank1SPUAddress     = v;
    size                     = FIELD(s32, g_SndBankSequenceSize, off + 4);
    v                        = FIELD(s32, g_SndBankHeaderSize, off + 8);
    w += size;
    v                        = w + v;
    g_SndBank2Header         = w;
    g_EmiBank2SequenceBuffer = v;
    g_EmiBank2VABHeader      = w;
    w                        = FIELD(s32, g_SndBankSPUAddress, off + 8);
    g_EmiBank2SERecords      = D_80148798;
    g_SndBank2Sequence       = v;
    g_EmiBank3VABId          = 3;
    g_EmiBank2SPUAddress     = w;
    size                     = FIELD(s32, g_SndBankSequenceSize, off + 8);
    w                        = FIELD(s32, g_SndBankHeaderSize, off + 12);
    v += size;
    w = v + w;
    /* FAKE: the block steers regalloc. */
    do {
        g_SndBank3Header         = v;
        g_SndBank3Sequence       = w;
        g_EmiBank3SequenceBuffer = w;
        g_EmiBank3VABHeader      = v;
        v                        = FIELD(s32, g_SndBankSPUAddress, off + 12);
        g_EmiBank3SERecords      = D_80148814;
        g_EmiBank4VABId          = 4;
        g_EmiBank3SPUAddress     = v;
        size                     = FIELD(s32, g_SndBankSequenceSize, off + 12);
        end                      = FIELD(s32, g_SndBankHeaderSize, off + 16);
        w += size;
        end                      = w + end;
        g_EmiBank4SequenceBuffer = end;
        g_EmiBank4VABHeader      = w;
        v                        = FIELD(s32, g_SndBankSPUAddress, off + 16);
        g_EmiBank4SERecords      = D_80148890;
        g_EmiBank5VABId          = 5;
        g_EmiBank4SPUAddress     = v;
        next                     = FIELD(s32, g_SndBankSequenceSize, off + 16);
        last                     = FIELD(s32, g_SndBankHeaderSize, off + 20);
        next                     = end + next;
        last                     = next + last;
        g_EmiBank5SequenceBuffer = last;
        g_EmiBank5VABHeader      = next;
        v                        = FIELD(s32, g_SndBankSPUAddress, off + 20);
        g_EmiBank5SERecords      = D_8014890C;
        g_EmiBank6VABId          = 6;
        g_EmiBank5SPUAddress     = v;
        size                     = FIELD(s32, g_SndBankSequenceSize, off + 20);
        v                        = FIELD(s32, g_SndBankHeaderSize, off + 24);
        {
            s32 bank_base = last + size;
            size          = bank_base;
        }
        v                        = size + v;
        g_EmiBank6SequenceBuffer = v;
        g_EmiBank6VABHeader      = size;
        off                      = FIELD(s32, g_SndBankSPUAddress, off + 24);
        g_SndBank4Header         = w;
        g_SndBank4Sequence       = end;
        g_SndBank5Header         = next;
        g_SndBank5Sequence       = last;
    } while (0);
    g_SndBank6Header     = size;
    g_SndBank6Sequence   = v;
    g_EmiBank6SPUAddress = off;
    g_EmiBank6SERecords  = D_80148988;
}

/* Waits for the overlay loader, then starts the selection cue of the requested selection unless it is already the active one. */
/* func_80161B24 */
MATCH void SND_BGMStart(u8 bgm_id, u8 cue_level, u8 cue_shape) {
    if (bgm_id != GAME_NONE) {
        if ((SND_BGMRequest(bgm_id) & BYTE_MASK) != 0) {
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
        }
        if (g_SaveData.snd_bgm_id != bgm_id) {
            SND_BGMPlay(bgm_id, cue_level, cue_shape);
        }
    }
}

/* Starts the sound entry when the bgm_id selection disagrees with the active one, or when no selection is active. */
/* func_80161BBC */
MATCH bool SND_BGMRequest(s32 bgm_id) {
    u8  current;
    u16 track_id;

    /* Byte-offset form: a plain array index spills the address pseudo and leaves an unused 8-byte frame slot that retail does not have. */
    current  = g_SaveData.snd_bgm_id;
    track_id = *(u16*)((u8*)g_BGMTracks + ((bgm_id & BYTE_MASK) << 2));
    if ((track_id != *(u16*)((u8*)g_BGMTracks + (current << 2))) || (current == GAME_NONE)) {
        EMI_ArchiveLoad(track_id);
        return 1;
    }
    return 0;
}

/* Sets the active selection cue: resolves the selection's two cue bytes, starts and stops the cue, stores the level, and publishes the id. */
/* func_80161C20 */
MATCH void SND_BGMPlay(s32 selection_id, s32 cue_level, s32 cue_shape) {
    u32 index;

    if ((selection_id & BYTE_MASK) != GAME_NONE) {
        index = (selection_id & BYTE_MASK) * 4;
        SND_SeqPlay(g_SelectionSepSlots[index], ((u8*)g_SelectionSequences)[index], 0, 0);
        SND_SeqFadeIn(g_SelectionSepSlots[index], ((u8*)g_SelectionSequences)[index], (u8)cue_level, (u8)cue_shape);
        D_80143F20            = cue_level & BYTE_MASK;
        g_SaveData.snd_bgm_id = selection_id;
    }
}

/* Starts the selection's cue effect: for any selection byte other than 0xFF, passes the two bytes of the selection's table row and the cue level and shape, both narrowed to a byte, to SND_SeqFadeOut. */
/* func_80161CD0 */
MATCH void SND_BGMFadeOut(u8 selection_id, s32 cue_level, s32 cue_shape) {
    if (selection_id != GAME_NONE) {
        SND_SeqFadeOut(g_BGMTracks[selection_id].sep_slot, g_BGMTracks[selection_id].sequence, cue_level & BYTE_MASK, cue_shape & BYTE_MASK);
    }
}

/* Pauses the sequence player for the sound entry selected by cue_id unless cue_id is 0xFF. */
/* func_80161D20 */
MATCH void SND_BGMPause(s32 cue_id) {
    Snd_ToggleSequencePlayer(SsSepPause, cue_id);
}

/* Replays the sound entry selected by cue_id unless cue_id is 0xFF. */
/* func_80161D74 */
MATCH void SND_BGMResume(s32 cue_id) {
    Snd_ToggleSequencePlayer(SsSepReplay, cue_id);
}

/* fills the libsnd function table the sequence player dispatches through */
/* func_80161DC8 */
MATCH static void SND_SeqInstallFuncs(void) {
    SsFCALL.noteon                 = _SsNoteOn;
    SsFCALL.programchange          = _SsSetProgramChange;
    SsFCALL.metaevent              = _SsGetMetaEvent;
    SsFCALL.pitchbend              = _SsSetPitchBend;
    SsFCALL.control[CC_NUMBER]     = _SsSetControlChange;
    SsFCALL.control[CC_MAINVOL]    = _SsContMainVol;
    SsFCALL.control[CC_PANPOT]     = _SsContPanpot;
    SsFCALL.control[CC_DAMPER]     = _SsContDamper;
    SsFCALL.control[CC_NRPN1]      = _SsContNrpn1;
    SsFCALL.control[CC_NRPN2]      = _SsContNrpn2;
    SsFCALL.control[CC_RPN1]       = _SsContRpn1;
    SsFCALL.control[CC_RPN2]       = _SsContRpn2;
    SsFCALL.control[CC_BANKCHANGE] = 0;
    SsFCALL.control[CC_EXTERNAL]   = 0;
    SsFCALL.control[CC_RESETALL]   = 0;
    SsFCALL.control[CC_DATAENTRY]  = _SsContDataEntry;
    SsFCALL.ccentry[0]             = 0;
    SsFCALL.ccentry[1]             = 0;
    SsFCALL.ccentry[2]             = 0;
    SsFCALL.ccentry[3]             = 0;
    SsFCALL.ccentry[4]             = 0;
    SsFCALL.ccentry[5]             = 0;
    SsFCALL.ccentry[6]             = 0;
    SsFCALL.ccentry[7]             = 0;
    SsFCALL.ccentry[8]             = 0;
    SsFCALL.ccentry[9]             = 0;
    SsFCALL.ccentry[10]            = 0;
    SsFCALL.ccentry[11]            = 0;
    SsFCALL.ccentry[12]            = 0;
    SsFCALL.ccentry[13]            = 0;
    SsFCALL.ccentry[14]            = 0;
    SsFCALL.ccentry[15]            = 0;
    SsFCALL.ccentry[16]            = 0;
    SsFCALL.ccentry[17]            = 0;
    SsFCALL.ccentry[18]            = 0;
    SsFCALL.ccentry[19]            = 0;
}
