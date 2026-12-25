#ifndef HOOKS_VIEWPORT_H
#define HOOKS_VIEWPORT_H

#include "platform/config.h"

#if MATCHING && (DECOMP_FEATURE_WIDESCREEN || defined(HOOK_VIEWPORT_LEFT) || defined(HOOK_VIEWPORT_RIGHT) || \
                 defined(HOOK_VIEWPORT_PANORAMA) || defined(VIEWPORT_RING_INSET) ||                          \
                 defined(HOOK_UI_PANEL_UPDATE_BEGIN) || defined(HOOK_UI_PANEL_UPDATE_END))
  #error "Host viewport hooks are invalid in a matching build"
#endif

/* Viewport in retail game coordinates, with exclusive right/bottom edges.
 * Enhanced hosts may extend the horizontal bounds. Retail and feature-disabled
 * builds use the original expressions. Vertical bounds are fixed. */
#include "hooks/viewport/cells.h"
#include "hooks/viewport/cull.h"
#include "hooks/viewport/ui.h"

/* Vertical expansion is not supported by the current renderer. */
#define HOOK_VIEWPORT_TOP()    (0)
#define HOOK_VIEWPORT_BOTTOM() (SCREEN_HEIGHT)
#define HOOK_VIEWPORT_HEIGHT() (SCREEN_HEIGHT)

#endif /* HOOKS_VIEWPORT_H */
