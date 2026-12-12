#ifndef SLUS_SOUND_H
#define SLUS_SOUND_H

#include "types.h"
#include "audio/se.h"
#include "match/match.h"
#include "engine/sound/xa/xa.h"
#include "engine/sound/sound.h"

/* The script section offsets the common bank's first cue. Retail passes
 * the sum in a full register without narrowing it at the call site. */
static inline void SND_PlaySectionSE(u16 section) {
    (FAKE((void (*)(s32))) SND_SEPlay)(section + EMI_SE_ID(SND_BANK_COMMON, 0));
}

#endif
