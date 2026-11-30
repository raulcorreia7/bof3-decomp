#ifndef OVERLAY_PLCHAR_PLP467_00_H
#define OVERLAY_PLCHAR_PLP467_00_H

/* The plchar/plp467/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      28

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801D03AC[];
/* D_801D03B8 */
extern Callback g_PlCharPecoRouteModeStepRoutines[];
/* D_801D03C4 */
extern Callback g_PlCharPersonalActionModeStepRoutines[];
/* D_801D03CC */
extern Callback g_PlCharPersonalActionSubModeRoutines[];
/* D_801D03E0 */
extern Callback g_PlCharFacingTurnSubModeRoutines[];
/* D_801D03EC */
extern Callback g_PlCharRyuAdultRouteModeStepRoutines[];
/* D_801D03F8 */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801D0404 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801D0410 */
extern Callback g_PlCharCharacterModeRoutines[];

extern s32      func_801CF3C0(void);
/* func_801CF564 */
extern void     PlChar_ProbeFacingClearance(void);
extern Callback g_PlCharReiRouteModeStepRoutines[];

/* func_801CEE44 */
s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y);

#endif
