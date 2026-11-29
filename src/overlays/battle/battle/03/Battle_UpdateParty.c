#include "battle_03.h"

/* func_801DECE0 */
MATCH void Battle_UpdateParty(void) {
    PartyMember* battle_work;
    PartyMember* next_battle_work;

    battle_work = g_Game.members;
    g_GameState = battle_work;
    SELF_SET(battle_work);
    Battle_DispatchPartyMode();

    next_battle_work = battle_work + 1;
    g_GameState      = next_battle_work;
    SELF_SET(next_battle_work);
    Battle_DispatchPartyMode();
    battle_work = next_battle_work + 1;

    g_Game.current = battle_work;
    SELF_SET(battle_work);
    Battle_DispatchPartyMode();
}
