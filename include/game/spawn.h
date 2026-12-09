#ifndef GAME_SPAWN_H
#define GAME_SPAWN_H

#include "types.h"
#include "sys/scratchpad.h"

/* The scratchpad base shared by the entity-spawn routines of the game and world overlays. */
/* D_1F800000 */
FAKE_ALIAS_DECL(ScratchPad g_ScratchPad);

#endif
