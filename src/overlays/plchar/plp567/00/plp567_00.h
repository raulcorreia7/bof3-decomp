#ifndef OVERLAY_PLCHAR_PLP567_00_H
#define OVERLAY_PLCHAR_PLP567_00_H

/* The plchar/plp567/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      31

/* D_801D078C */
extern Callback g_PlCharMomoRouteModeHandlers[];
/* D_801D0798 */
extern Callback g_PlCharLinkSlotModeHandlers[];
/* D_801D07A4 */
extern Callback g_PlCharPecoRouteModeHandlers[];
/* D_801D07B0 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D07B8 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D07CC */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D07D8 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801D07E4 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D07F0 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D07FC */
extern Callback g_PlCharCharacterModeHandlers[];

/* func_801CF224 */
s32        PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
extern s32 func_801CF7A0(void);

/* func_801CF944 */
extern void PlChar_ProbeFacingClearance(void);

#endif
