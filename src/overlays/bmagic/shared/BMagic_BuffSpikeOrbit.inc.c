#include "overlays/bmagic/shared/BMagic_BuffSpikeOrbitBody.inc.c"

/* func_801F00EC (magic062), func_801F0260 (magic082) */
MATCH void BMagic_BuffSpikeOrbit(void) {
    BMAGIC_BUFF_SPIKE_ORBIT_BODY(BMagic_BuffSpikeDrawGlow, BMagic_BuffSpikeDraw, Effect_Reset);
}
