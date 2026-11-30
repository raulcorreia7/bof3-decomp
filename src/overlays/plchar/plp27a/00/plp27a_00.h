#ifndef OVERLAY_PLCHAR_PLP27A_00_H
#define OVERLAY_PLCHAR_PLP27A_00_H

/* The plchar/plp27a/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 17

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
/* D_801CF914 */
extern Callback g_PlCharRyuAdultRouteModeStepRoutines[];
/* D_801CF920 */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801CF92C */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CF938 */
extern Callback g_PlCharCharacterModeRoutines[];

#endif
