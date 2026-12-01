#include "engine/game/00/game_00.h"

/* Runs the location guide of the world map region the leader stands in. */
MATCH void WorldMap_RunLocationGuide(void) {
    g_WorldMapGuides[WorldMap_FindRegion() & BYTE_MASK]();
}
