#ifndef HOOKS_MODS_DISPATCH_H
#define HOOKS_MODS_DISPATCH_H

#include "hooks/mods/ids.h"
#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/* Unified Layer 2 -> Layer 1 IoC provider binding: defining BOF3_HOOK_ABI_PROVIDER
 * routes all domain hook macros through one 3-primitive Bof3HookProvider while
 * preserving explicit per-macro overrides when defined by a host. */
#if !MATCHING && !PSX_ABI && defined(BOF3_HOOK_ABI_PROVIDER)
  #define BOF3_HOOK_ARG(x)                                                      ((s64)(sptr)(x))
  #define BOF3_HOOK_NARGS_IMPL(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, n, ...) n
  #define BOF3_HOOK_NARGS(...) BOF3_HOOK_NARGS_IMPL(__VA_ARGS__, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1)
  #define BOF3_HOOK_CAT2(a, b) a##b
  #define BOF3_HOOK_CAT(a, b)  BOF3_HOOK_CAT2(a, b)
  #define BOF3_HOOK_CALL_VAL(id, val, n, arr)                                                  \
      Bof3Hook_InterceptValue((BOF3_HOOK_ABI_PROVIDER), (u16)(id), (s64)(val), (u8)(n), (arr))
  #define BOF3_HOOK_VALUE_2(id, v)     BOF3_HOOK_CALL_VAL(id, v, 0u, NULL)
  #define BOF3_HOOK_VALUE_3(id, v, a1) BOF3_HOOK_CALL_VAL(id, v, 1u, ((const s64[]){BOF3_HOOK_ARG(a1)}))
  #define BOF3_HOOK_VALUE_4(id, v, a1, a2)                                                 \
      BOF3_HOOK_CALL_VAL(id, v, 2u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2)}))
  #define BOF3_HOOK_VALUE_5(id, v, a1, a2, a3)                                                                \
      BOF3_HOOK_CALL_VAL(id, v, 3u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3)}))
  #define BOF3_HOOK_VALUE_6(id, v, a1, a2, a3, a4)                                                                    \
      BOF3_HOOK_CALL_VAL(id, v, 4u,                                                                                   \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4)}))
  #define BOF3_HOOK_VALUE_7(id, v, a1, a2, a3, a4, a5)                                                              \
      BOF3_HOOK_CALL_VAL(id, v, 5u,                                                                                 \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                                        BOF3_HOOK_ARG(a5)}))
  #define BOF3_HOOK_VALUE_8(id, v, a1, a2, a3, a4, a5, a6)                                                          \
      BOF3_HOOK_CALL_VAL(id, v, 6u,                                                                                 \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                                        BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6)}))
  #define BOF3_HOOK_VALUE_9(id, v, a1, a2, a3, a4, a5, a6, a7)                                                      \
      BOF3_HOOK_CALL_VAL(id, v, 7u,                                                                                 \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                                        BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6), BOF3_HOOK_ARG(a7)}))
  #define BOF3_HOOK_VALUE_10(id, v, a1, a2, a3, a4, a5, a6, a7, a8)                                                   \
      BOF3_HOOK_CALL_VAL(id, v, 8u,                                                                                   \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4),   \
                                        BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6), BOF3_HOOK_ARG(a7), BOF3_HOOK_ARG(a8)}))
  #define BOF3_HOOK_CALL_EVT(id, n, arr) Bof3Hook_EmitEventArgs((BOF3_HOOK_ABI_PROVIDER), (u16)(id), (u8)(n), (arr))
  #define BOF3_HOOK_EVENT_1(id)          BOF3_HOOK_CALL_EVT(id, 0u, NULL)
  #define BOF3_HOOK_EVENT_2(id, a1)      BOF3_HOOK_CALL_EVT(id, 1u, ((const s64[]){BOF3_HOOK_ARG(a1)}))
  #define BOF3_HOOK_EVENT_3(id, a1, a2)                                                 \
      BOF3_HOOK_CALL_EVT(id, 2u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2)}))
  #define BOF3_HOOK_EVENT_4(id, a1, a2, a3)                                                                \
      BOF3_HOOK_CALL_EVT(id, 3u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3)}))
  #define BOF3_HOOK_EVENT_5(id, a1, a2, a3, a4)                                                                       \
      BOF3_HOOK_CALL_EVT(id, 4u,                                                                                      \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4)}))
  #define BOF3_HOOK_EVENT_6(id, a1, a2, a3, a4, a5)                                                                 \
      BOF3_HOOK_CALL_EVT(id, 5u,                                                                                    \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                                        BOF3_HOOK_ARG(a5)}))
  #define BOF3_HOOK_EVENT_7(id, a1, a2, a3, a4, a5, a6)                                                             \
      BOF3_HOOK_CALL_EVT(id, 6u,                                                                                    \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                                        BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6)}))
  #define BOF3_HOOK_EVENT_8(id, a1, a2, a3, a4, a5, a6, a7)                                                         \
      BOF3_HOOK_CALL_EVT(id, 7u,                                                                                    \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                                        BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6), BOF3_HOOK_ARG(a7)}))
  #define BOF3_HOOK_EVENT_9(id, a1, a2, a3, a4, a5, a6, a7, a8)                                                       \
      BOF3_HOOK_CALL_EVT(id, 8u,                                                                                      \
                         ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4),   \
                                        BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6), BOF3_HOOK_ARG(a7), BOF3_HOOK_ARG(a8)}))
  #define BOF3_HOOK_DISPATCH_INTERCEPT(id, res, n, arr)                                  \
      Bof3Hook_InterceptFunc((BOF3_HOOK_ABI_PROVIDER), (u16)(id), (res), (u8)(n), (arr))
  #define BOF3_HOOK_FUNC_2(id, r)     BOF3_HOOK_DISPATCH_INTERCEPT(id, r, 0u, NULL)
  #define BOF3_HOOK_FUNC_3(id, r, a1) BOF3_HOOK_DISPATCH_INTERCEPT(id, r, 1u, ((const s64[]){BOF3_HOOK_ARG(a1)}))
  #define BOF3_HOOK_FUNC_4(id, r, a1, a2)                                                            \
      BOF3_HOOK_DISPATCH_INTERCEPT(id, r, 2u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2)}))
  #define BOF3_HOOK_FUNC_5(id, r, a1, a2, a3) \
      BOF3_HOOK_DISPATCH_INTERCEPT(id, r, 3u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3)}))
  #define BOF3_HOOK_FUNC_6(id, r, a1, a2, a3, a4)                                                                 \
      BOF3_HOOK_DISPATCH_INTERCEPT(                                                                               \
          id, r, 4u, ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4)}))
  #define BOF3_HOOK_FUNC_7(id, r, a1, a2, a3, a4, a5)                                                      \
      BOF3_HOOK_DISPATCH_INTERCEPT(id, r, 5u,                                                              \
                                   ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), \
                                                  BOF3_HOOK_ARG(a4), BOF3_HOOK_ARG(a5)}))
  #define BOF3_HOOK_FUNC_8(id, r, a1, a2, a3, a4, a5, a6)                                                    \
      BOF3_HOOK_DISPATCH_INTERCEPT(id, r, 6u,                                                                \
                                   ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3),   \
                                                  BOF3_HOOK_ARG(a4), BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6)}))
  #define BOF3_HOOK_FUNC_9(id, r, a1, a2, a3, a4, a5, a6, a7)                                        \
      BOF3_HOOK_DISPATCH_INTERCEPT(                                                                  \
          id, r, 7u,                                                                                 \
          ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4), \
                         BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6), BOF3_HOOK_ARG(a7)}))
  #define BOF3_HOOK_FUNC_10(id, r, a1, a2, a3, a4, a5, a6, a7, a8)                                     \
      BOF3_HOOK_DISPATCH_INTERCEPT(                                                                    \
          id, r, 8u,                                                                                   \
          ((const s64[]){BOF3_HOOK_ARG(a1), BOF3_HOOK_ARG(a2), BOF3_HOOK_ARG(a3), BOF3_HOOK_ARG(a4),   \
                         BOF3_HOOK_ARG(a5), BOF3_HOOK_ARG(a6), BOF3_HOOK_ARG(a7), BOF3_HOOK_ARG(a8)}))
  #ifndef HOOK_VALUE
    #define HOOK_VALUE(...) BOF3_HOOK_CAT(BOF3_HOOK_VALUE_, BOF3_HOOK_NARGS(__VA_ARGS__))(__VA_ARGS__)
  #endif
  #ifndef HOOK_EVENT
    #define HOOK_EVENT(...) BOF3_HOOK_CAT(BOF3_HOOK_EVENT_, BOF3_HOOK_NARGS(__VA_ARGS__))(__VA_ARGS__)
  #endif
  #ifndef HOOK_FIX
    #define HOOK_FIX(id) Bof3Hook_InterceptToggle((BOF3_HOOK_ABI_PROVIDER), (u16)(id), HOOK_FLAG_FIX)
  #endif
  #ifndef HOOK_FEATURE
    #define HOOK_FEATURE(id) Bof3Hook_InterceptToggle((BOF3_HOOK_ABI_PROVIDER), (u16)(id), HOOK_FLAG_FEATURE)
  #endif
  #ifndef HOOK_ROW
    #define HOOK_ROW(id, row, index)                                                                        \
        Bof3Hook_ResolveRow((BOF3_HOOK_ABI_PROVIDER), (u16)(id), (const volatile void*)(row), (u32)(index))
  #endif
  #ifndef HOOK_TABLE_BASE
    #define HOOK_TABLE_BASE(name, default_base)                                                                \
        Bof3Hook_ResolveBase((BOF3_HOOK_ABI_PROVIDER), (u16)(BOF3_HOOK_BASE_ID_##name), #name, (default_base))
  #endif
  #ifndef HOOK_TABLE_COUNT
    #define HOOK_TABLE_COUNT(name, default_count)                                                         \
        Bof3Hook_DispatchRowCount((BOF3_HOOK_ABI_PROVIDER), (u16)(BOF3_HOOK_BASE_ID_##name), #name, NULL, \
                                  (u32)(default_count))
  #endif
  #ifndef HOOK_CAP
    #define HOOK_CAP(name, default_val)                                                                            \
        Bof3Hook_InterceptCap((BOF3_HOOK_ABI_PROVIDER), (u16)(BOF3_HOOK_CAP_ID_##name), #name, (s64)(default_val))
  #endif
  #ifndef HOOK_FUNC_CALL
    #define HOOK_FUNC_CALL(...) BOF3_HOOK_CAT(BOF3_HOOK_FUNC_, BOF3_HOOK_NARGS(__VA_ARGS__))(__VA_ARGS__)
  #endif
#endif

/* GCC 2.7.2 predates standard variadic macros. */
#if PSX_ABI
  #ifndef HOOK_VALUE
    #define HOOK_VALUE(id, value, context...) (value)
  #endif
  #ifndef HOOK_EVENT
    #define HOOK_EVENT(id, context...) (0)
  #endif
#else
  #ifndef HOOK_VALUE
    #define HOOK_VALUE(id, value, ...) (value)
  #endif
  #ifndef HOOK_EVENT
    #define HOOK_EVENT(id, ...) (0)
  #endif
#endif

#ifndef HOOK_FIX
  #define HOOK_FIX(id) (0)
#endif
#if MATCHING
  #define HOOK_FIX_DO(id, body) ((void)0)
#else
  #define HOOK_FIX_DO(id, body) \
      do {                      \
          if (HOOK_FIX(id)) {   \
              body;             \
          }                     \
      } while (0)
#endif

#ifndef HOOK_FEATURE
  #define HOOK_FEATURE(id) (0)
#endif
#if MATCHING
  #define HOOK_FEATURE_DO(id, body) ((void)0)
#else
  #define HOOK_FEATURE_DO(id, body) \
      do {                          \
          if (HOOK_FEATURE(id)) {   \
              body;                 \
          }                         \
      } while (0)
#endif

#ifndef HOOK_ROW
  #define HOOK_ROW(id, row, index) (row)
#endif

#ifdef HOOK_TABLE_BASE
  #define HOOK_TABLE_BASE_ENABLED 1
#else
  #define HOOK_TABLE_BASE_ENABLED             0
  #define HOOK_TABLE_BASE(name, default_base) (default_base)
#endif

#define HOOK_TABLE_PTR(elem_type, name, default_base)        ((elem_type*)HOOK_TABLE_BASE(name, (default_base)))
#define HOOK_TABLE_ROWS(elem_type, cols, name, default_base) ((elem_type(*)[cols])HOOK_TABLE_BASE(name, (default_base)))
#define HOOK_TABLE_STRUCT(struct_type, name, default_record) (*(struct_type*)HOOK_TABLE_BASE(name, &(default_record)))

#ifdef HOOK_TABLE_COUNT
  #define HOOK_TABLE_COUNT_ENABLED 1
#else
  #define HOOK_TABLE_COUNT_ENABLED              0
  #define HOOK_TABLE_COUNT(name, default_count) (default_count)
#endif

#ifndef HOOK_CAP
  #define HOOK_CAP(name, default_val) (default_val)
#endif

#if MATCHING
  #define HOOK_SELECT(matching_expr, host_expr) (matching_expr)
  #define HOOK_LEVEL_LIMIT(default_count)       (default_count)
  #ifndef HOOK_PROTO
    #define HOOK_PROTO(params) ()
  #endif
#else
  #define HOOK_SELECT(matching_expr, host_expr) (host_expr)

SEAM_HELPER static inline u32 Hook_MinU32(u32 a, u32 b) {
    return a < b ? a : b;
}

SEAM_HELPER static inline u32 Hook_LevelLimitValue(u32 default_count) {
    u32 limit = Hook_MinU32((u32)HOOK_TABLE_COUNT(level_growth, default_count), (u32)HOOK_CAP(level, default_count));
    return Hook_MinU32(limit, default_count);
}

  #define HOOK_LEVEL_LIMIT(default_count)       Hook_LevelLimitValue((u32)(default_count))
  #ifndef HOOK_PROTO
    #define HOOK_PROTO(params) params
  #endif
#endif

#if MATCHING || !defined(HOOK_BATTLE_POLL_SPAWN)
  #define HOOK_BATTLE_POLL_SPAWN(spawn_enemy, enemy_count, living_count, max_slots) ((void)0)
#endif

#if MATCHING
  #if PSX_ABI
    #define HOOK_FUNC(id, ret_type, args...)    ((void)0)
    #define HOOK_FUNC_VOID(id, args...)         ((void)0)
    #define HOOK_UPDATE(id, lvalue, context...) ((void)0)
  #else
    #define HOOK_FUNC(id, ret_type, ...) ((void)0)
    #define HOOK_FUNC_VOID(id, ...)      ((void)0)
    #define HOOK_UPDATE(id, lvalue, ...) ((void)0)
  #endif
#elif PSX_ABI
  #ifndef HOOK_FUNC_CALL
    #define HOOK_FUNC_CALL(id, result, args...) (0)
  #endif
  #define HOOK_FUNC(id, ret_type, args...)                 \
      do {                                                 \
          s32 hook_ret__ = 0;                              \
          if (HOOK_FUNC_CALL((id), &hook_ret__, ##args)) { \
              return (ret_type)hook_ret__;                 \
          }                                                \
      } while (0)
  #define HOOK_FUNC_VOID(id, args...)                  \
      do {                                             \
          if (HOOK_FUNC_CALL((id), (s32*)0, ##args)) { \
              return;                                  \
          }                                            \
      } while (0)
  #define HOOK_UPDATE(id, lvalue, context...) ((lvalue) = HOOK_VALUE(id, lvalue, ##context))
#else
  #ifndef HOOK_FUNC_CALL
    #define HOOK_FUNC_CALL(id, result, ...) (0)
  #endif
  #define HOOK_FUNC(id, ret_type, ...)                            \
      do {                                                        \
          s32 hook_ret__ = 0;                                     \
          if (HOOK_FUNC_CALL((id), &hook_ret__, ##__VA_ARGS__)) { \
              return (ret_type)hook_ret__;                        \
          }                                                       \
      } while (0)
  #define HOOK_FUNC_VOID(id, ...)                             \
      do {                                                    \
          if (HOOK_FUNC_CALL((id), (s32*)0, ##__VA_ARGS__)) { \
              return;                                         \
          }                                                   \
      } while (0)
  #define HOOK_UPDATE(id, lvalue, ...) ((lvalue) = HOOK_VALUE(id, lvalue, ##__VA_ARGS__))
#endif

#endif /* HOOKS_MODS_DISPATCH_H */
