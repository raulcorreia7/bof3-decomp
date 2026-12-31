#ifndef MATCH_SCENE_H
#define MATCH_SCENE_H

#include "platform/config.h"
#include "platform/port.h"

/* Hardware calls each linked address directly. The native slot loader adapts
 * each loaded overlay's actual function signature to SceneActorCallback or Callback. */
#if PSX_ABI && !defined(BOF3_NATIVE_SLOTS_H)
  #define DECLARE_SCENE_HANDLERS(list, resident) struct scene_handler_decl
  #define BIND_SCENE_HANDLER(fn)                 (SceneActorCallback) fn
  #define DECLARE_CALLBACK_HANDLERS(list)        struct callback_handler_decl
  #define BIND_CALLBACK_HANDLER(fn)              (Callback) fn
  #define SCENE_ACTOR_THUNK_0(fn)                struct scene_actor_thunk_##fn
  #define SCENE_ACTOR_THUNK_1(fn, T)             struct scene_actor_thunk_##fn
  #define SCENE_ACTOR_THUNK_2(fn, T)             struct scene_actor_thunk_##fn
  #define SCENE_ACTOR_BIND(fn)                   (SceneActorCallback)(void (*)(void)) fn
  #define SCENE_EVENT_THUNK_0(fn)                struct scene_event_thunk_##fn
  #define SCENE_EVENT_BIND(fn)                   (SceneEventCallback)(Callback) fn
  #define SCENE_HOOK_THUNK_0(fn)                 struct scene_hook_thunk_##fn
  #define SCENE_HOOK_BIND(fn)                    (s8 (*)(void))(void (*)(void)) fn
  #define CALLBACK_THUNK_1_ZERO(fn)              struct callback_thunk_##fn
  #define CALLBACK_THUNK_BIND(fn)                (Callback) fn
#else
  #define SCENE_SIGNATURE(fn) native_scene_##fn(void* actor, void* flags)
  #define DECLARE_SCENE_HANDLERS(list, resident) \
      static void SCENE_SIGNATURE(resident) {    \
          (void)actor;                           \
          (void)flags;                           \
          resident();                            \
      }                                          \
      void list(SCENE_SIGNATURE)
  #define BIND_SCENE_HANDLER(fn)          native_scene_##fn
  #define CALLBACK_SIGNATURE(fn)          native_callback_##fn(void)
  #define DECLARE_CALLBACK_HANDLERS(list) void list(CALLBACK_SIGNATURE)
  #define BIND_CALLBACK_HANDLER(fn)       native_callback_##fn
  #define SCENE_ACTOR_THUNK_0(fn)                                                  \
      PORT_HELPER static void native_scene_actor_##fn(void* entity, void* flags) { \
          (void)entity;                                                            \
          (void)flags;                                                             \
          (void)fn();                                                              \
      }                                                                            \
      struct scene_actor_thunk_##fn
  #define SCENE_ACTOR_THUNK_1(fn, T)                                               \
      PORT_HELPER static void native_scene_actor_##fn(void* entity, void* flags) { \
          (void)flags;                                                             \
          (void)fn((T)entity);                                                     \
      }                                                                            \
      struct scene_actor_thunk_##fn
  #define SCENE_ACTOR_THUNK_2(fn, T)                                               \
      PORT_HELPER static void native_scene_actor_##fn(void* entity, void* flags) { \
          (void)fn((T)entity, flags);                                              \
      }                                                                            \
      struct scene_actor_thunk_##fn
  #define SCENE_ACTOR_BIND(fn) native_scene_actor_##fn
  #define SCENE_EVENT_THUNK_0(fn)                                                 \
      PORT_HELPER static void native_scene_event_##fn(void* entity, u32* flags) { \
          (void)entity;                                                           \
          (void)flags;                                                            \
          (void)fn();                                                             \
      }                                                                           \
      struct scene_event_thunk_##fn
  #define SCENE_EVENT_BIND(fn) native_scene_event_##fn
  #define SCENE_HOOK_THUNK_0(fn)                           \
      PORT_HELPER static s8 native_scene_hook_##fn(void) { \
          fn();                                            \
          return 0;                                        \
      }                                                    \
      struct scene_hook_thunk_##fn
  #define SCENE_HOOK_BIND(fn) native_scene_hook_##fn
  #define CALLBACK_THUNK_1_ZERO(fn)                              \
      PORT_HELPER static void native_callback_thunk_##fn(void) { \
          fn(0);                                                 \
      }                                                          \
      struct callback_thunk_##fn
  #define CALLBACK_THUNK_BIND(fn) native_callback_thunk_##fn
#endif
#endif
