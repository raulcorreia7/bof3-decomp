#ifndef OVERLAY_PLCHAR_PLP478_00_H
#define OVERLAY_PLCHAR_PLP478_00_H

/* The plchar/plp478/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 20

/* D_801CF6D8 */
extern Callback g_PlCharReiRouteModeHandlers[];
/* D_801CF6E4 */
extern Callback g_PlCharRyuAdultRouteModeHandlers[];
/* D_801CF6F0 */
extern Callback g_PlCharWalkProbeModeHandlers[];
/* D_801CF6FC */
extern Callback g_PlCharNinaAdultRouteModeHandlers[];
/* D_801CF708 */
extern Callback g_PlCharSpawnedActorTurnModeHandlers[];
/* D_801CF710 */
extern Callback g_PlCharRouteModeHandlers[];
/* D_801CF71C */
extern Callback g_PlCharCharacterModeHandlers[];

/* LOGO.EXE is loaded independently, this call targets its reviewed entry address rather than linking LOGO.EXE into SLUS_004.22. */
void func_801CE758(void);
#endif
