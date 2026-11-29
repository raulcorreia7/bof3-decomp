#include "engine/slus/slus.h"

/* Turns the SPU reverb unit off. */
MATCH void SsUtReverbOff(void) {
    SpuSetReverb(SPU_OFF);
}
