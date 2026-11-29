#include "engine/slus/slus.h"

/* dispatches an SE's bank and record, updates interpolated channel
 * values, and keys the requested SPU voices.
 */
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
    initial_mode3:
        g_SndSELayer3KeyedVoice =
            SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVabId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note, g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode2:
        g_SndSELayer2KeyedVoice =
            SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVabId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note, g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode1:
        g_SndSELayer1KeyedVoice =
            SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVabId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note, g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode0:
        g_SndSELayer0KeyedVoice =
            SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVabId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note, g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_done:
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
            goto queue_array_guard; /* once per active SE */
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
        SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVabId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note, g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special2:
    g_SndSELayer2KeyedVoice =
        SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVabId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note, g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special1:
    g_SndSELayer1KeyedVoice =
        SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVabId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note, g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special0:
    g_SndSELayer0KeyedVoice =
        SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVabId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note, g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeR, g_SndSEVolumeR);
    }
    goto queue_update; /* shared active-SE update */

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
    if (g_SndSELayers == 2) {
        goto queue_standard2;
    }
    if (g_SndSELayers != 3) {
        return;
    }
queue_standard3:
    g_SndSELayer3KeyedVoice =
        SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVabId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note, g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard2:
    g_SndSELayer2KeyedVoice =
        SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVabId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note, g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard1:
    g_SndSELayer1KeyedVoice =
        SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVabId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note, g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard0:
    g_SndSELayer0KeyedVoice =
        SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVabId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note, g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_update:
    g_SndSELastVoice     = g_SndSELayer0SPUVoice;
    g_SndSELastRetrigger = g_SndSERetrigger;
queue_done:;
}
