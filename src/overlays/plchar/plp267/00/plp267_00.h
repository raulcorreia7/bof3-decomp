#ifndef OVERLAY_PLCHAR_PLP267_00_H
#define OVERLAY_PLCHAR_PLP267_00_H

/* The plchar/plp267/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      30

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801D0988[];
/* D_801D0994 */
extern Callback g_PlCharGarrFieldTaskModeHandlers[];
/* D_801D099C */
extern Callback g_PlCharPecoRouteModeHandlers[];
/* D_801D09A8 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D09B0 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D09C4 */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D09D0 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801D09DC */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D09E8 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D09F4 */
extern Callback g_PlCharCharacterModeHandlers[];

extern s32  func_801CF99C(void);
/* func_801CFB40 */
extern void PlChar_ProbeFacingClearance(void);

/* func_801CF420 */
s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y);

#endif
