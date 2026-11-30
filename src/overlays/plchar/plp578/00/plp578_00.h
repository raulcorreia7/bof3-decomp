#ifndef OVERLAY_PLCHAR_PLP578_00_H
#define OVERLAY_PLCHAR_PLP578_00_H

/* The plchar/plp578/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801CFAB8[];
/* D_801CFAC4 */
extern Callback g_PlCharLinkSlotModeStepRoutines[];
/* D_801CFAD0 */
extern Callback g_PlCharRyuAdultRouteModeStepRoutines[];
/* D_801CFADC */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801CFAE8 */
extern Callback g_PlCharNinaAdultRouteModeStepRoutines[];
/* D_801CFAF4 */
extern Callback g_PlCharSpawnedActorTurnModeStepRoutines[];
/* D_801CFAFC */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFB08 */
extern Callback g_PlCharCharacterModeRoutines[];
extern Callback g_PlCharMomoRouteModeStepRoutines[];

#endif
