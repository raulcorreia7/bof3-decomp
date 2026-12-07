/* Frees the two palette fade targets of the actor slot and resets the area work. Members: Actor_FreePaletteFades (scena03, area032, area085) and Scene_FreePaletteFades (scena03). */
#include "common/palette_fades.h"

MATCH void Actor_FreePaletteFades(void) {
    ACTOR_FREE_PALETTE_FADES();
}
