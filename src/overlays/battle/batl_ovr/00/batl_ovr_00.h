#ifndef OVERLAY_BATTLE_BATL_OVR_00_H
#define OVERLAY_BATTLE_BATL_OVR_00_H

#include "overlays/battle/battle.h"

/* FAKE: g_Battle.ui_step as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleUIStep);
extern GuestCallback g_BattleGameOverStepHandlers[];

/* The party's start screen positions: one 24-byte row per party size, three (x, y) s32 pairs
 * copied to each member's unk_2E and unk_30. */
extern s32 g_BattleGameOverPartyPositions[3][3][2];

#endif
