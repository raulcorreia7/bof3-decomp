#ifndef COMMON_PALETTE_FADES_H
#define COMMON_PALETTE_FADES_H

/* Frees the two palette fade targets of the actor slot and resets the area work. */
#define ACTOR_FREE_PALETTE_FADES()                              \
    GFX_PaletteFreeFadeTarget(&g_Actors[SELF(Actor)->vars[0]]); \
    GFX_PaletteFreeFadeTarget(&g_Actors[SELF(Actor)->vars[1]]); \
    Actor_Clear()

#endif
