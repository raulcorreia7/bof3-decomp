#ifndef OVERLAY_PLCHAR_PLP578_00_H
#define OVERLAY_PLCHAR_PLP578_00_H

/* The plchar/plp578/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* D_801CFAB8 */
extern Callback g_PlCharMomoRouteModeHandlers[];
/* D_801CFAC4 */
extern Callback g_PlCharLinkSlotModeHandlers[];
/* D_801CFAD0 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801CFADC */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CFAE8 */
extern Callback g_PlCharNinaAdultRouteModeHandlers[];
/* D_801CFAF4 */
extern Callback g_PlCharSpawnedActorTurnModeHandlers[];
/* D_801CFAFC */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CFB08 */
extern Callback g_PlCharCharacterModeHandlers[];

#endif
