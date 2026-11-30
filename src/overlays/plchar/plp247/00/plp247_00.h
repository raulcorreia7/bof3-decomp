#ifndef OVERLAY_PLCHAR_PLP247_00_H
#define OVERLAY_PLCHAR_PLP247_00_H

/* The plchar/plp247/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 20

/* D_801CFAFC */
extern Callback g_PlCharGarrRouteModeHandlers[];
/* D_801CFB08 */
extern Callback g_PlCharGarrFieldTaskModeHandlers[];
/* D_801CFB10 */
extern Callback g_PlCharReiRouteModeHandlers[];
/* D_801CFB1C */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801CFB28 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CFB34 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CFB40 */
extern Callback g_PlCharCharacterModeHandlers[];

#endif
