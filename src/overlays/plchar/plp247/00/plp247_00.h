#ifndef OVERLAY_PLCHAR_PLP247_00_H
#define OVERLAY_PLCHAR_PLP247_00_H

/* The plchar/plp247/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 20

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801CFAFC[];
/* D_801CFB08 */
extern Callback g_PlCharGarrFieldTaskModeRoutines[];
/* D_801CFB10 */
extern Callback g_PlCharReiRouteModeRoutines[];
/* D_801CFB1C */
extern Callback g_PlCharRyuAdultRouteModeRoutines[];
/* D_801CFB28 */
extern Callback g_PlCharWalkProbeModeRoutines[];
/* D_801CFB34 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFB40 */
extern Callback g_PlCharCharacterModeRoutines[];

#endif
