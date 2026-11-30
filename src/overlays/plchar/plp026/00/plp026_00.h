#ifndef OVERLAY_PLCHAR_PLP026_00_H
#define OVERLAY_PLCHAR_PLP026_00_H

/* The plchar/plp026/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      30

/* D_801D0A54 */
extern Callback g_PlCharRyuRouteModeStepHandlers[];
/* D_801D0A60 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D0A6C */
extern Callback g_PlCharGarrRouteModeHandlers[];
/* D_801D0A78 */
extern Callback g_PlCharGarrFieldTaskModeHandlers[];
/* D_801D0A80 */
extern Callback g_PlCharPecoRouteModeHandlers[];
/* D_801D0A8C */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D0A94 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D0AA8 */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D0AB4 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D0AC0 */
extern Callback g_PlCharCharacterModeHandlers[];

/* func_801D0148 */
s32  PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
void func_801D0354(s32 type, s32 x, s32 y, s32 code);

extern s32 func_801D06C4(void);

/* func_801D0868 */
extern void PlChar_ProbeFacingClearance(void);

#endif
