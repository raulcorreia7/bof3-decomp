#ifndef SLUS_STATE_VIEW_H
#define SLUS_STATE_VIEW_H

#include "hooks/bof3_hook_abi.h"
#include "area/area.h"
#include "battle/records.h"
#include "game/game.h"
#include "game/records.h"
#include "game/state.h"
#include "menu/save_data.h"
#include "scenario/flags.h"
#include "slus/data.h"
#include "slus/exports.h"

#if !MATCHING
/* Populates a Bof3StateView with pointers to live retail engine state tables. */
MOD_HELPER static inline void Bof3Hook_GetLiveStateView(Bof3StateView* view) {
    Bof3Hook_InitStateView(view, ACTOR_COUNT + PARTY_ACTOR_COUNT, &g_SaveData, &g_ScenarioState, g_ScriptVars, g_Actors,
                           g_SpawnedActors, &g_Battle, &g_Game, &g_GameArea, &g_AreaCamera);
}
#endif

#endif /* SLUS_STATE_VIEW_H */
