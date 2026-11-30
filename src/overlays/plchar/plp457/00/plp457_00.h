#ifndef OVERLAY_PLCHAR_PLP457_00_H
#define OVERLAY_PLCHAR_PLP457_00_H

/* The plchar/plp457/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 21

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
/* D_801CF918 */
extern Callback g_PlCharLinkSlotModeStepRoutines[];
/* D_801CF924 */
extern Callback g_PlCharRyuAdultRouteModeStepRoutines[];
/* D_801CF930 */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801CF93C */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CF948 */
extern Callback g_PlCharCharacterModeRoutines[];

#endif
