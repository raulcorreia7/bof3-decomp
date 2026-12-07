/* The battlers show and hide. */
#include "engine/slus/slus.h"

/* Clears bit 6 of the three boot flag bytes. */
/* func_8015C0B8 */
MATCH void Party_BattlersShow(void) {
    g_Game.members[0].header.flags &= ~ACTOR_FLAG_HIDDEN;
    g_Game.members[1].header.flags &= ~ACTOR_FLAG_HIDDEN;
    g_Game.members[2].header.flags &= ~ACTOR_FLAG_HIDDEN;
}

/* Sets bit 6 of the three boot flag bytes. */
/* func_8015C100 */
MATCH void Party_BattlersHide(void) {
    g_Game.members[0].header.flags |= ACTOR_FLAG_HIDDEN;
    g_Game.members[1].header.flags |= ACTOR_FLAG_HIDDEN;
    g_Game.members[2].header.flags |= ACTOR_FLAG_HIDDEN;
}
