#ifndef OVERLAY_PLCHAR_PLP025_00_H
#define OVERLAY_PLCHAR_PLP025_00_H

/* The plchar/plp025/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* D_801CFFA8 */
extern Callback g_PlCharRyuRouteModeStepHandlers[];
/* D_801CFFB4 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CFFC0 */
extern Callback g_PlCharGarrRouteModeHandlers[];
/* D_801CFFCC */
extern Callback g_PlCharGarrFieldTaskModeHandlers[];
/* D_801CFFD4 */
extern Callback g_PlCharMomoRouteModeHandlers[];
/* D_801CFFE0 */
extern Callback g_PlCharLinkSlotModeHandlers[];
/* D_801CFFEC */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CFFF8 */
extern Callback g_PlCharCharacterModeHandlers[];

#endif
