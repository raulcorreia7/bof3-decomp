#ifndef OVERLAY_PLCHAR_PLP278_00_H
#define OVERLAY_PLCHAR_PLP278_00_H

/* The plchar/plp278/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 22

/* D_801CFCB4 */
extern Callback g_PlCharGarrRouteModeHandlers[];
/* D_801CFCC0 */
extern Callback g_PlCharGarrFieldTaskModeHandlers[];
/* D_801CFCC8 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801CFCD4 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CFCE0 */
extern Callback g_PlCharNinaAdultRouteModeHandlers[];
/* D_801CFCEC */
extern Callback g_PlCharSpawnedActorTurnModeHandlers[];
/* D_801CFCF4 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CFD00 */
extern Callback g_PlCharCharacterModeHandlers[];

#endif
