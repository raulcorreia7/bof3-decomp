#ifndef OVERLAY_PLCHAR_PLP678_00_H
#define OVERLAY_PLCHAR_PLP678_00_H

/* The plchar/plp678/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      30

/* D_801D0564 */
extern Callback g_PlCharPecoRouteModeHandlers[];
/* D_801D0570 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D0578 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D058C */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D0598 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801D05A4 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D05B0 */
extern Callback g_PlCharNinaAdultRouteModeHandlers[];
/* D_801D05BC */
extern Callback g_PlCharSpawnedActorTurnModeHandlers[];
/* D_801D05C4 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D05D0 */
extern Callback g_PlCharCharacterModeHandlers[];

/* func_801CEC28 */
s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
s32 func_801CF1A4(void);

/* func_801CF348 */
void PlChar_ProbeFacingClearance(void);

#endif
