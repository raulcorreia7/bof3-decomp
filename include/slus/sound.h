#ifndef SLUS_SOUND_H
#define SLUS_SOUND_H

#include "types.h"
#include "audio/se.h"
#include "match/match.h"
#include "engine/sound/xa/xa.h"
#include "engine/sound/sound.h"

/* Retail passes the full sum without narrowing it at the call site. */
#define SND_PLAY_SE_ID (FAKE((void (*)(s32))) SND_SEPlay)

static inline void SND_PlaySectionSE(u16 section) {
    SND_PLAY_SE_ID(section + EMI_SE_ID(SND_BANK_COMMON, 0));
}

#endif
