#include "engine/game/00/game_00.h"

/* func_8019F98C */
MATCH void Actor_RunTaskMode(void) {
    g_TaskModeRoutines[SELF(Actor)->header.mode]();
}
