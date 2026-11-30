#ifndef OVERLAY_PLCHAR_PLP349_00_H
#define OVERLAY_PLCHAR_PLP349_00_H

/* The plchar/plp349/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 0

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      22

/* The field work row this overlay moves, at scratchpad 0x1F800044. */
extern Callback D_801CF5EC[];
/* D_801CF5F8 */
extern Callback g_PlCharPersonalActionModeStepRoutines[];
/* D_801CF600 */
extern Callback g_PlCharPersonalActionSubModeRoutines[];
/* D_801CF614 */
extern Callback g_PlCharFacingTurnSubModeRoutines[];
/* D_801CF620 */
extern Callback g_PlCharReiRouteModeStepRoutines[];
/* D_801CF62C */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CF638 */
extern Callback g_PlCharCharacterModeRoutines[];
extern Callback g_PlCharTeepoRouteModeStepRoutines[];

/* func_801CEC18 */
s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y);

#endif
