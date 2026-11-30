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

/* D_801D0858 */
extern Callback g_PlCharRyuRouteModeStepHandlers[];
/* D_801D0864 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D0870 */
extern Callback g_PlCharMomoRouteModeHandlers[];
/* D_801D087C */
extern Callback g_PlCharLinkSlotModeHandlers[];
/* D_801D0888 */
extern Callback g_PlCharPecoRouteModeHandlers[];
/* D_801D0894 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D089C */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D08B0 */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D08BC */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D08C8 */
extern Callback g_PlCharCharacterModeHandlers[];

/* func_801CFF4C */
s32  PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
void func_801D0158(s32 type, s32 x, s32 y, s32 code);

extern s32 func_801D04C8(void);

/* func_801D066C */
extern void PlChar_ProbeFacingClearance(void);

#endif
