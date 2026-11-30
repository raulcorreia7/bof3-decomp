#ifndef OVERLAY_PLCHAR_PLP025_00_H
#define OVERLAY_PLCHAR_PLP025_00_H

/* The plchar/plp025/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* The field work row this overlay moves, at scratchpad 0x1F800044. */

extern Callback D_801CFFA8[];
extern Callback D_801CFFB4[];
extern Callback D_801CFFC0[];
extern Callback D_801CFFCC[];
extern Callback D_801CFFD4[];
extern Callback D_801CFFE0[];
/* D_801CFFEC */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFFF8 */
extern Callback g_PlCharCharacterModeRoutines[];

#endif
