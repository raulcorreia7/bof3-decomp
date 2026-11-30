#ifndef OVERLAY_PLCHAR_PLP026_00_H
#define OVERLAY_PLCHAR_PLP026_00_H

/* The plchar/plp026/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_ProbeCellSpawnLinked
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT      30

/* func_801D0148 */
s32  PlChar_ProbeCellSpawnLinked(s16 x, s16 y);
void func_801D0354(s32 type, s32 x, s32 y, s32 code);

extern s32 func_801D06C4(void);

/* func_801D0868 */
extern void PlChar_ProbeFacingClearance(void);

#endif
