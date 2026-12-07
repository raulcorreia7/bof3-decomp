/* Frees the two palette fade targets of the actor slot and resets the area work. Members: Actor_FreePaletteFades (scena03, area032, area085) and Scene_FreePaletteFades (scena03). */
#include "common/palette_fades.h"

/* func_801F35B4 (area032), func_801F36B4 (area085), func_801F7334 (scena03) */
MATCH void Actor_FreePaletteFades(void) {
    ACTOR_FREE_PALETTE_FADES();
}
