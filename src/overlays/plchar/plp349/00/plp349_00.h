#ifndef OVERLAY_PLCHAR_PLP349_00_H
#define OVERLAY_PLCHAR_PLP349_00_H

/* The plchar/plp349/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 0

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      22

/* D_801CF5EC */
extern Callback g_PlCharTeepoRouteModeHandlers[];
/* D_801CF5F8 */
extern Callback g_PlCharPersonalActionModeHandlers[];
/* D_801CF600 */
extern Callback g_PlCharPersonalActionSubModeHandlers[];
/* D_801CF614 */
extern Callback g_PlCharFacingTurnSubModeHandlers[];
/* D_801CF620 */
extern Callback g_PlCharReiRouteModeHandlers[];
/* D_801CF62C */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CF638 */
extern Callback g_PlCharCharacterModeHandlers[];

/* func_801CEC18 */
s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y);

#endif
