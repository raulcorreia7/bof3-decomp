#ifndef OVERLAY_PLCHAR_PLP478_00_H
#define OVERLAY_PLCHAR_PLP478_00_H

/* The plchar/plp478/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 20

void PlChar_AdvanceScript(void);
void PlChar_RunFacingInteract(void);
void PlChar_WalkStep(void);
void PlChar_ClearFieldMode(void);
void PlChar_ClearModeIfSlotFree(void);
void PlChar_RunNinaAdultRouteMode(void);
void PlChar_UpdateReiRouteMode(void);
void PlChar_RunRyuAdultRouteMode(void);
void PlChar_RunSpawnedActorTurnMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_StartSpawnedActorTurn(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScript(void);
void PlChar_RunStepScriptRyuAdult(void);
void PlChar_StartFacingTurn(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnNinaAdult(void);

#endif
