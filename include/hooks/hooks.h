#ifndef HOOKS_HOOKS_H
#define HOOKS_HOOKS_H

#include "platform/config.h"
#include "platform/types.h"

/*
 * Runtime, overlay, QoL, and widescreen hooks.
 *
 * Every hook defaults to a neutral retail-equivalent no-op or identity so
 * PS1 Vanilla, PS1 Vanilla++, Chocolate, and Enhanced ports compile from one
 * shared C core. A host port (or PS1 Vanilla++ build for QoL hooks) may
 * override any hook before including this header.
 */

#ifndef DECOMP_ON_FRAME_BOUNDARY
#define DECOMP_ON_FRAME_BOUNDARY() ((void)0)
#endif

#ifndef DECOMP_EMI_LOAD_ENTRY
#if TARGET_PSX
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
#else
#define DECOMP_EMI_LOAD_ENTRY(load_arg, first_word, sz) ((void)(load_arg), (void)(first_word), (void)(sz), 0)
#endif
#endif

#ifndef DECOMP_PLAY_LOGO_MOVIE
#define DECOMP_PLAY_LOGO_MOVIE() (0)
#endif

#ifndef DECOMP_SCRIPT_ROUTE_WAIT
#define DECOMP_SCRIPT_ROUTE_WAIT(ticks) (ticks)
#endif

#ifndef DECOMP_AREA_LOAD_REF
#define DECOMP_AREA_LOAD_REF(id, sym) ((void*)&(sym))
#endif

#ifndef DECOMP_WORLD_MAP_REF
#define DECOMP_WORLD_MAP_REF(id, sym) (&(sym))
#endif

#ifndef DECOMP_COPY_KERNEL_ENTRY
#define DECOMP_COPY_KERNEL_ENTRY ((uptr)0)
#endif

/* Widescreen extent hook: extra horizontal columns per side beyond 320px (0 = retail 4:3).
 * Retail and feature-disabled builds use the original 4:3 expressions.
 * Opt-in host builds derive the render bounds from DECOMP_WIDESCREEN_EXTRA_COLS(). */
#if TARGET_PSX || !DECOMP_FEATURE_WIDESCREEN

#undef DECOMP_WIDESCREEN_EXTRA_COLS
#define DECOMP_WIDESCREEN_EXTRA_COLS() (0)
#define DECOMP_WS_FULLSCREEN_X()       (0)
#define DECOMP_WS_FULLSCREEN_W()       (SCREEN_WIDTH)
#define DECOMP_WS_FULLSCREEN_RIGHT()   (SCREEN_WIDTH)
#define DECOMP_WS_RING_INSET(inset)    (inset)
#define DECOMP_WS_CELL_CULL_X(sx)      ((u16)((sx) + 0x32) >= 0x1A5U)
#define DECOMP_WS_SPRITE_CULL(actor, sx, sy)                            \
    do {                                                                \
        if ((u16)((sx) + 0x40) > 0x1C0 || (u16)((sy) + 0x40) > 0x170) { \
            (actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;              \
            return;                                                     \
        }                                                               \
        (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                 \
    } while (0)
#define DECOMP_WS_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)                                          \
    if ((((pad_r) + SCREEN_WIDTH) < (x)) || ((x) < -(s32)(pad_l)) || (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || \
        ((s16)(sy) < -(s32)(pad_t))) {                                                                          \
        SELF(Actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                      \
        return;                                                                                                 \
    }                                                                                                           \
    (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN
#define DECOMP_WS_EXPAND_TILE(tile)   ((void)0)
#define DECOMP_WS_CLOUD_START()       (0)
#define DECOMP_WS_LEFT_IF(cond, val)  (val)
#define DECOMP_WS_RIGHT_IF(cond, val) (val)

#else /* native widescreen */

#ifndef DECOMP_WIDESCREEN_EXTRA_COLS
#define DECOMP_WIDESCREEN_EXTRA_COLS() (0)
#endif
#define DECOMP_WS_FULLSCREEN_X()     (-(s32)DECOMP_WIDESCREEN_EXTRA_COLS())
#define DECOMP_WS_FULLSCREEN_W()     (SCREEN_WIDTH + 2 * (s32)DECOMP_WIDESCREEN_EXTRA_COLS())
#define DECOMP_WS_FULLSCREEN_RIGHT() (SCREEN_WIDTH + (s32)DECOMP_WIDESCREEN_EXTRA_COLS())
#ifndef DECOMP_WS_RING_INSET
#define DECOMP_WS_RING_INSET(inset)                                                                          \
    ((DECOMP_WIDESCREEN_EXTRA_COLS() <= 0) ? (inset)                                                         \
                                           : (((inset) > ((DECOMP_WIDESCREEN_EXTRA_COLS() + 39) / 40))       \
                                                  ? ((inset) - ((DECOMP_WIDESCREEN_EXTRA_COLS() + 39) / 40)) \
                                                  : 0))
#endif
#define DECOMP_WS_CELL_CULL_X(sx)                                     \
    ((u32)((s32)(sx) + 0x32 + (s32)DECOMP_WIDESCREEN_EXTRA_COLS()) >= \
     (u32)(0x1A5U + 2U * (u32)DECOMP_WIDESCREEN_EXTRA_COLS()))
#define DECOMP_WS_SPRITE_CULL(actor, sx, sy)                                                                         \
    do {                                                                                                             \
        s32 ws_extra_ = (s32)DECOMP_WIDESCREEN_EXTRA_COLS();                                                         \
        if ((u16)((sx) + 0x40) > 0x1C0 || (u16)((sy) + 0x40) > 0x170) {                                              \
            (actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                           \
        } else {                                                                                                     \
            (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                          \
        }                                                                                                            \
        if ((u32)((s32)(s16)(sx) + 0x40 + ws_extra_) > (u32)(0x1C0 + 2 * ws_extra_) || (u16)((sy) + 0x40) > 0x170) { \
            return;                                                                                                  \
        }                                                                                                            \
    } while (0)
#define DECOMP_WS_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)                                              \
    do {                                                                                                            \
        s32 ws_extra_ = (s32)DECOMP_WIDESCREEN_EXTRA_COLS();                                                        \
        if ((((pad_r) + SCREEN_WIDTH) < (x)) || ((x) < -(s32)(pad_l)) || (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || \
            ((s16)(sy) < -(s32)(pad_t))) {                                                                          \
            SELF(Actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                      \
        } else {                                                                                                    \
            (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                         \
        }                                                                                                           \
        if ((((pad_r) + SCREEN_WIDTH + ws_extra_) < (x)) || ((x) < -(s32)(pad_l) - ws_extra_) ||                    \
            (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || ((s16)(sy) < -(s32)(pad_t))) {                               \
            return;                                                                                                 \
        }                                                                                                           \
    } while (0)
#define DECOMP_WS_EXPAND_TILE(tile)                                           \
    do {                                                                      \
        if ((tile)->x0 == 0 && (tile)->w >= SCREEN_WIDTH) {                   \
            (tile)->x0 = DECOMP_WS_FULLSCREEN_X();                            \
            (tile)->w  = (tile)->w + 2 * (s32)DECOMP_WIDESCREEN_EXTRA_COLS(); \
        }                                                                     \
    } while (0)
#define DECOMP_WS_CLOUD_START()       (DECOMP_WIDESCREEN_EXTRA_COLS() > 0 ? -1 : 0)
#define DECOMP_WS_LEFT_IF(cond, val)  ((cond) ? DECOMP_WS_FULLSCREEN_X() : (val))
#define DECOMP_WS_RIGHT_IF(cond, val) ((cond) ? DECOMP_WS_FULLSCREEN_RIGHT() : (val))

#endif /* native widescreen */

#endif /* HOOKS_HOOKS_H */
