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

/* The field work row this overlay moves, at scratchpad 0x1F800044. */

extern Callback D_801D0630[];
/* D_801D063C */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801D0648 */
extern Callback g_PlCharNinaRouteModeStepRoutines[];
/* D_801D0654 */
extern Callback g_PlCharSpawnedActorTurnModeStepRoutines[];
/* D_801D065C */
extern Callback g_PlCharPecoRouteModeStepRoutines[];
/* D_801D0668 */
extern Callback g_PlCharPersonalActionModeStepRoutines[];
/* D_801D0670 */
extern Callback g_PlCharPersonalActionSubModeRoutines[];
/* D_801D0684 */
extern Callback g_PlCharFacingTurnSubModeRoutines[];
/* D_801D0690 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801D069C */
extern Callback g_PlCharCharacterModeRoutines[];

/* func_801CFD24 */
s32        PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
extern s32 func_801D02A0(void);

/* func_801D0444 */
extern void     PlChar_ProbeFacingClearance(void);
extern Callback g_PlCharRyuRouteModeStepRoutines[];

#endif
