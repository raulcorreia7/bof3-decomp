#ifndef OVERLAY_PLCHAR_PLP012_00_H
#define OVERLAY_PLCHAR_PLP012_00_H

/* The plchar/plp012/00 overlay's local declarations. */

/* The two route directions this character program turns between. */
#define CHARACTER_FACING_AWAY FACING_LEFT
#define CHARACTER_FACING_BACK FACING_UP

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 22

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801CFD80[];
/* D_801CFD8C */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801CFD98 */
extern Callback g_PlCharNinaRouteModeStepRoutines[];
/* D_801CFDA4 */
extern Callback g_PlCharSpawnedActorTurnModeStepRoutines[];
/* D_801CFDAC */
extern Callback g_PlCharGarrRouteModeStepRoutines[];
/* D_801CFDB8 */
extern Callback g_PlCharGarrFieldTaskModeStepRoutines[];
/* D_801CFDC0 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFDCC */
extern Callback g_PlCharCharacterModeRoutines[];
extern Callback g_PlCharRyuRouteModeStepRoutines[];

#endif
