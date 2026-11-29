#include "engine/slus/slus.h"

/* Stops every voice of every live selection effect. */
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
