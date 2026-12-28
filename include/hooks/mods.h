#ifndef HOOKS_MODS_H
#define HOOKS_MODS_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/* Mod hooks: a generic pair a host defines before this header.
 *
 *   HOOK_VALUE(id, value, context...)  a filter: returns value, possibly changed, of value's type
 *   HOOK_EVENT(id, context...)         a notification: nonzero cancels where the site allows it
 *
 * Without a host HOOK_VALUE is value and HOOK_EVENT is 0, so the build is the retail game.
 * docs/mod-hooks.md lists every site and its context. */

#if MATCHING &&                                                                                                       \
    (defined(HOOK_VALUE) || defined(HOOK_EVENT) || defined(HOOK_FIX) || defined(HOOK_FEATURE) || defined(HOOK_ROW) || \
     defined(HOOK_FUNC_CALL) || defined(HOOK_TABLE_BASE) || defined(HOOK_TABLE_COUNT) || defined(HOOK_CAP) ||         \
     defined(HOOK_BATTLE_POLL_SPAWN) || defined(BOF3_HOOK_ABI_PROVIDER))
  #error "Host mod hooks are invalid in a matching build"
#endif

#if !MATCHING && defined(BOF3_HOOK_ABI_PROVIDER)
  #include "hooks/bof3_hook_abi.h"
#endif

/* Only hosts with a provider need draw-local context across calls. */
#if defined(HOOK_VALUE) || defined(HOOK_EVENT) || defined(HOOK_TEXT_DRAW_BEGIN) || \
    (!MATCHING && !PSX_ABI && defined(BOF3_HOOK_ABI_PROVIDER))
  #define HOOK_PROVIDER_ENABLED 1
#else
  #define HOOK_PROVIDER_ENABLED 0
#endif

#include "hooks/mods/ids.h"
#include "hooks/mods/dispatch.h"
#include "hooks/mods/battle.h"
#include "hooks/mods/shop.h"
#include "hooks/mods/party.h"
#include "hooks/mods/field.h"

#endif /* HOOKS_MODS_H */
