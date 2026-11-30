#ifndef OVERLAY_PLCHAR_PLP457_00_H
#define OVERLAY_PLCHAR_PLP457_00_H

/* The plchar/plp457/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 21

/* D_801CF918 */
extern Callback g_PlCharLinkSlotModeHandlers[];
/* D_801CF924 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801CF930 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CF93C */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CF948 */
extern Callback g_PlCharCharacterModeHandlers[];

#endif
