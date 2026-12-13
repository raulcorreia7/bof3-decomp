#ifndef UI_TEXT_LOOKUP_H
#define UI_TEXT_LOOKUP_H

#include "hooks/mods.h"

/* A shared offset can name multiple slots. Observe the selector while it is still available. */
#if MATCHING
#define TextLookup(source, family, group, slot) ((void)0)
#else
static inline void TextLookup(const u8* source, int family, int group, s16 slot) {
    (void)HOOK_EVENT(HOOK_TEXT_LOOKUP, source, family, group, slot, g_GameAreaId);
}
#endif

#endif
