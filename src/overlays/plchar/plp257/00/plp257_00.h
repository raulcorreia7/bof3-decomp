#ifndef OVERLAY_PLCHAR_PLP257_00_H
#define OVERLAY_PLCHAR_PLP257_00_H

/* The plchar/plp257/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    20

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

void PlChar_RunGarrFieldTask(void);
void PlChar_TickPauseTimer(void);
void PlChar_ClaimLinkSlot(void);
void PlChar_PollScriptRequest(void);
void PlChar_StartFreeFacing(void);
void PlChar_AdvanceScript(void);
void PlChar_RunFacingInteract(void);
void PlChar_UpdateGarrFieldTaskMode(void);
void PlChar_UpdateGarrRouteMode(void);
void PlChar_UpdateLinkSlotMode(void);
void PlChar_UpdateMomoRouteMode(void);
void PlChar_RunRyuAdultRouteMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_WalkStep(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_AdvanceFacingTurn(void);
void PlChar_RunStepScript(void);
void PlChar_RunStepScriptGarr(void);
void PlChar_StartNearestFacingTurn(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnGarr(void);

#endif
