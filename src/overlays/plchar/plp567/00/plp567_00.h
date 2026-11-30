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

/* func_801CF224 */
s32        PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
extern s32 func_801CF7A0(void);

/* func_801CF944 */
extern void PlChar_ProbeFacingClearance(void);

#endif
