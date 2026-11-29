#include "engine/game/00/game_00.h"

MATCH void Game_FishingUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameFishingStepRoutines;
    state    = g_GameEntrySubstate;
    handlers[state]();
}
