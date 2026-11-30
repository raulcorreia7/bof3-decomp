#ifndef OVERLAY_PLCHAR_PLP257_00_H
#define OVERLAY_PLCHAR_PLP257_00_H

/* The plchar/plp257/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* D_801CFEDC */
extern Callback g_PlCharGarrRouteModeHandlers[];
/* D_801CFEE8 */
extern Callback g_PlCharGarrFieldTaskModeHandlers[];
/* D_801CFEF0 */
extern Callback g_PlCharMomoRouteModeHandlers[];
/* D_801CFEFC */
extern Callback g_PlCharLinkSlotModeHandlers[];
/* D_801CFF08 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801CFF14 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CFF20 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CFF2C */
extern Callback g_PlCharCharacterModeHandlers[];

#endif
