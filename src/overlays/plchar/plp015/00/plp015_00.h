#ifndef OVERLAY_PLCHAR_PLP015_00_H
#define OVERLAY_PLCHAR_PLP015_00_H

/* The plchar/plp015/00 overlay's local declarations. */

/* The two route directions this character program turns between. */
#define CHARACTER_FACING_AWAY FACING_LEFT
#define CHARACTER_FACING_BACK FACING_UP

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

/* The field work row this overlay moves, at scratchpad 0x1F800044. */

extern Callback D_801CFB84[];
/* D_801CFB90 */
extern Callback g_PlCharWalkProbeModeRoutines[];
/* D_801CFB9C */
extern Callback g_PlCharNinaRouteModeRoutines[];
/* D_801CFBA8 */
extern Callback g_PlCharSpawnedActorTurnModeRoutines[];
/* D_801CFBB0 */
extern Callback g_PlCharMomoRouteModeRoutines[];
/* D_801CFBBC */
extern Callback g_PlCharLinkSlotModeRoutines[];
/* D_801CFBC8 */
extern Callback g_PlCharRouteModeRoutines[];
/* D_801CFBD4 */
extern Callback g_PlCharCharacterModeRoutines[];
extern Callback g_PlCharRyuRouteModeStepRoutines[];

#endif
