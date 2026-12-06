#ifndef OVERLAY_PLCHAR_PLP278_00_H
#define OVERLAY_PLCHAR_PLP278_00_H

/* The plchar/plp278/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 22

void PlChar_RunGarrFieldTask(void);
void PlChar_TickPauseTimer(void);
void PlChar_AdvanceScript(void);
void PlChar_RunFacingInteract(void);
void PlChar_WalkStep(void);
void PlChar_ClearModeIfSlotFree(void);
void PlChar_UpdateGarrFieldTaskMode(void);
void PlChar_UpdateGarrRouteMode(void);
void PlChar_RunNinaAdultRouteMode(void);
void PlChar_RunRyuAdultRouteMode(void);
void PlChar_RunSpawnedActorTurnMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_StartSpawnedActorTurn(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScript(void);
void PlChar_RunStepScriptGarr(void);
void PlChar_StartFacingTurn(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnGarr(void);

#endif
