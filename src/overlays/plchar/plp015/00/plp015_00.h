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

void PlChar_AdvanceScript(void);
void PlChar_RunFacingInteract(void);
/* func_801CE770 */
void PlChar_StartFacingInteract(void);
void PlChar_ClearModeIfSlotFree(void);
void PlChar_StartSpawnedActorTurn(void);
void PlChar_ClaimLinkSlot(void);
void PlChar_PollScriptRequest(void);
void PlChar_UpdateLinkSlotMode(void);
void PlChar_UpdateMomoRouteMode(void);
void PlChar_UpdateNinaRouteMode(void);
void PlChar_UpdateRyuRouteMode(void);
void PlChar_RunSpawnedActorTurnMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_StartFreeFacing(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScript(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnMomo(void);
/* func_801CE448 */
void PlChar_StartTurnRyu(void);
/* func_801CE628 */
void PlChar_RunStepScriptRyu(void);

#endif
