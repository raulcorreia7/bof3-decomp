#ifndef OVERLAY_PLCHAR_PLP056_00_H
#define OVERLAY_PLCHAR_PLP056_00_H

/* The plchar/plp056/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      31

/* The field work row this overlay moves, at scratchpad 0x1F800044. */

extern Callback D_801D0858[];
/* D_801D0864 */
extern Callback g_PlCharWalkProbeModeStepRoutines[];
/* D_801D0870 */
extern Callback g_PlCharMomoRouteModeStepRoutines[];
/* D_801D087C */
extern Callback g_PlCharLinkSlotModeStepRoutines[];
/* D_801D0888 */
extern Callback g_PlCharPecoRouteModeStepRoutines[];
/* D_801D0894 */
extern Callback g_PlCharPersonalActionModeStepRoutines[];
/* D_801D089C */
extern Callback g_PlCharPersonalActionSubModeRoutines[];
/* D_801D08B0 */
extern Callback g_PlCharFacingTurnSubModeRoutines[];
/* D_801D08BC */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801D08C8 */
extern Callback g_PlCharCharacterModeRoutines[];

/* func_801CFF4C */
s32  PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
void func_801D0158(s32 type, s32 x, s32 y, s32 code);

extern s32 func_801D04C8(void);

/* func_801D066C */
extern void     PlChar_ProbeFacingClearance(void);
extern Callback g_PlCharRyuRouteModeStepRoutines[];

#endif
