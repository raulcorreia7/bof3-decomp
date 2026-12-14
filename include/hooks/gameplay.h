#ifndef HOOKS_GAMEPLAY_H
#define HOOKS_GAMEPLAY_H

#include "hooks/mods.h"
#include "platform/config.h"

/* GCC 2.7.2 reserves stack space even for a call in an unreachable branch. */
#if MATCHING
#define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (1u)
#else
#define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (Item_Add((category), (item), 1, 0) ? 0u : 1u)
#endif

/* Whether skill notes cost no Skill Ink: the ink check, its removal and the menu dimming all read this. */
#define SKILL_INK_FREE() HOOK_VALUE(HOOK_SKILL_INK_FREE, Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN))

#endif /* HOOKS_GAMEPLAY_H */
