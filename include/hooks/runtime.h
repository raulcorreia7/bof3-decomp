#ifndef HOOKS_RUNTIME_H
#define HOOKS_RUNTIME_H

#include "platform/config.h"

#if MATCHING && (defined(HOOK_RESUME_SITE) || defined(HOOK_FRAME_BOUNDARY) || defined(HOOK_LOGO_MOVIE) ||    \
                 defined(HOOK_ROUTE_WAIT) || defined(HOOK_FIELD_CAMERA) || defined(HOOK_FIELD_CAMERA_RESET))
#error "Host runtime hooks are invalid in a matching build"
#endif

/* Only mark suspension points where resumption reads no unsaved local values.
 * IDs persist in native snapshots. Zero is reserved for an unknown caller. */
#define HOOK_RESUME_MAIN_LOOP     1
#define HOOK_RESUME_FRONTEND_INIT 2
#define HOOK_RESUME_FIRST_LOAD    3
#define HOOK_RESUME_GAME_LOAD     4
#define HOOK_RESUME_TITLE_LOOP    5
#define HOOK_RESUME_TITLE_LOAD    6
#define HOOK_RESUME_GAME_LOOP     7
#ifndef HOOK_RESUME_SITE
#define HOOK_RESUME_SITE(site) ((void)0)
#endif

#ifndef HOOK_FRAME_BOUNDARY
#define HOOK_FRAME_BOUNDARY() ((void)0)
#endif

/* Observers must copy the pose before projection and never write back into the camera. */
#ifndef HOOK_FIELD_CAMERA
#define HOOK_FIELD_CAMERA(frame, area, scene, camera, dx, dy, dz) ((void)0)
#endif
#ifndef HOOK_FIELD_CAMERA_RESET
#define HOOK_FIELD_CAMERA_RESET() ((void)0)
#endif

#ifndef HOOK_LOGO_MOVIE
#define HOOK_LOGO_MOVIE() (0)
#endif

#ifndef HOOK_ROUTE_WAIT
#define HOOK_ROUTE_WAIT(ticks) (ticks)
#endif

#endif /* HOOKS_RUNTIME_H */
