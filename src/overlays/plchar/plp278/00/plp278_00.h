#ifndef OVERLAY_PLCHAR_PLP278_00_H
#define OVERLAY_PLCHAR_PLP278_00_H

/* The plchar/plp278/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 22

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801CFCB4[];
/* D_801CFCC0 */
extern Callback g_PlCharGarrFieldTaskModeRoutines[];
/* D_801CFCC8 */
extern Callback g_PlCharRyuAdultRouteModeRoutines[];
/* D_801CFCD4 */
extern Callback g_PlCharWalkProbeModeRoutines[];
/* D_801CFCE0 */
extern Callback g_PlCharNinaAdultRouteModeRoutines[];
/* D_801CFCEC */
extern Callback g_PlCharSpawnedActorTurnModeRoutines[];
/* D_801CFCF4 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFD00 */
extern Callback g_PlCharCharacterModeRoutines[];

#endif
