#ifndef OVERLAY_PLCHAR_PLP034_00_H
#define OVERLAY_PLCHAR_PLP034_00_H

/* The plchar/plp034/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              func_801CF940
#define CHAR_PERSONAL_ACTION_HAS_CUE 0

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      28

/* D_801D02F4 */
extern Callback g_PlCharRyuRouteModeStepHandlers[];
/* D_801D0300 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801D030C */
extern Callback g_PlCharTeepoRouteModeHandlers[];
/* D_801D0318 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801D0320 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801D0334 */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801D0340 */
extern Callback g_PlCharReiRouteModeHandlers[];
/* D_801D034C */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801D0358 */
extern Callback g_PlCharCharacterModeHandlers[];

s32 func_801CF940(s16 x, s16 y);

void func_801CFB4C(s32 type, s32 x, s32 y, s32 code);

#endif
