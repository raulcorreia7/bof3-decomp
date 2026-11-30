#ifndef OVERLAY_PLCHAR_PLP257_00_H
#define OVERLAY_PLCHAR_PLP257_00_H

/* The plchar/plp257/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801CFEDC[];
/* D_801CFEE8 */
extern Callback g_PlCharGarrFieldTaskModeRoutines[];
/* D_801CFEF0 */
extern Callback g_PlCharMomoRouteModeRoutines[];
/* D_801CFEFC */
extern Callback g_PlCharLinkSlotModeRoutines[];
/* D_801CFF08 */
extern Callback g_PlCharRyuAdultRouteModeRoutines[];
/* D_801CFF14 */
extern Callback g_PlCharWalkProbeModeRoutines[];
/* D_801CFF20 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFF2C */
extern Callback g_PlCharCharacterModeRoutines[];

#endif
