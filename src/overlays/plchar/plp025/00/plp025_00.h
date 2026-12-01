#ifndef OVERLAY_PLCHAR_PLP025_00_H
#define OVERLAY_PLCHAR_PLP025_00_H

/* The plchar/plp025/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE    10

/* The tail callback table's entry count in this image. */
#define PLCHAR_STEP_TABLE_COUNT 23

void PlChar_AdvanceScript(void);
void PlChar_RunFacingInteract(void);
void PlChar_StartFacingInteract(void);
void PlChar_RunGarrFieldTask(void);
void PlChar_TickPauseTimer(void);
void PlChar_ClaimLinkSlot(void);
void PlChar_PollScriptRequest(void);
void PlChar_RunGarrFieldTaskMode(void);
void PlChar_RunGarrRouteMode(void);
void PlChar_RunLinkSlotMode(void);
void PlChar_RunMomoRouteMode(void);
void PlChar_RunRyuRouteMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_StartFreeFacing(void);

void Actor_EndRoute(void);

void PlChar_RunStepScript(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnMomo(void);
void PlChar_StartTurnRyu(void);
void PlChar_RunStepScriptRyu(void);

#endif
