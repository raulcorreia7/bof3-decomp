#ifndef OVERLAY_PLCHAR_PLP016_00_H
#define OVERLAY_PLCHAR_PLP016_00_H

/* The plchar/plp016/00 overlay's local declarations. */

/* The two route directions this character program turns between. */
#define CHARACTER_FACING_AWAY FACING_LEFT
#define CHARACTER_FACING_BACK FACING_UP

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      30

/* D_801D0630 */
extern Callback g_PlCharRyuRouteModeStepHandlers[];
/* D_801D063C */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D0648 */
extern Callback g_PlCharNinaRouteModeHandlers[];
/* D_801D0654 */
extern Callback g_PlCharSpawnedActorTurnModeHandlers[];
/* D_801D065C */
extern Callback g_PlCharPecoRouteModeHandlers[];
/* D_801D0668 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D0670 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D0684 */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D0690 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D069C */
extern Callback g_PlCharCharacterModeHandlers[];

/* func_801CFD24 */
s32        PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
extern s32 func_801D02A0(void);

/* func_801D0444 */
extern void PlChar_ProbeFacingClearance(void);

#endif
