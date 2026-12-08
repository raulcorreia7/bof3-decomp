/* func_801F00EC (magic062), func_801F0260 (magic082) */
MATCH void BMagic_BuffSpikeOrbit(void) {
#define BMAGIC_ORBIT_DRAW_GLOW BMagic_BuffSpikeDrawGlow
#define BMAGIC_ORBIT_DRAW_BODY BMagic_BuffSpikeDraw
#define BMAGIC_ORBIT_CLEAR_FN  Effect_Reset
#include "overlays/bmagic/shared/BMagic_BuffSpikeOrbitBody.inc.c"
}
