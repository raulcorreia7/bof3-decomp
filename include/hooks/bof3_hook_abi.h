#ifndef HOOKS_BOF3_HOOK_ABI_H
#define HOOKS_BOF3_HOOK_ABI_H

/* Layer 1: Zero-dependency C11 Inversion-of-Control Hook ABI.
 *
 * Exposes three minimal producer primitives with zero knowledge of external
 * consumers (cheats, scripting runtimes, haptics, or UI):
 *   1. Table/Data base indirection (HOOK_PRIMITIVE_DATA)
 *   2. Domain Events (HOOK_PRIMITIVE_EVENT)
 *   3. Priority-Ordered Interceptors (HOOK_PRIMITIVE_INTERCEPTOR) returning
 *      HOOK_CONTINUE, HOOK_MODIFY, or HOOK_CANCEL across standard priority bands.
 *
 * Layer 2 (include/hooks/mods.h) binds BOF3 domain hook identifiers onto these
 * primitives. Under MATCHING=1 this header emits zero symbols and zero bytes. */

#include "platform/config.h"

#define BOF3_HOOK_ABI_VERSION 1u

#if !MATCHING

  #include "platform/attributes.h"
  #include "platform/types.h"

  #ifdef __cplusplus
extern "C" {
  #endif

  #define BOF3_HOOK_MAX_ARGS         8u

    /* Generated descriptor count by tools/checks/mod_hooks.py --write. */
  #define BOF3_HOOK_DESCRIPTOR_COUNT 249u
/* End of generated descriptor count. */

/* The three minimal Inversion-of-Control hook primitives. */
typedef enum Bof3HookType {
    HOOK_PRIMITIVE_DATA        = 0, /* table/record base indirection and typed row overlays */
    HOOK_PRIMITIVE_EVENT       = 1, /* domain lifecycle notification (observe or cancel) */
    HOOK_PRIMITIVE_INTERCEPTOR = 2, /* priority-ordered value, cap, toggle, or function interceptor */
    HOOK_PRIMITIVE_COUNT       = 3
} Bof3HookType;

/* Verdict returned by an event observer or priority-ordered interceptor. */
typedef enum Bof3HookVerdict {
    HOOK_CONTINUE = 0, /* leave state unchanged and continue to lower-priority entries */
    HOOK_MODIFY   = 1, /* value or result was updated; continue to lower-priority entries */
    HOOK_CANCEL   = 2  /* short-circuit remaining entries and suppress retail body */
} Bof3HookVerdict;

/* Standard interceptor execution priority bands (ascending order). */
typedef enum Bof3HookPriority {
    HOOK_PRIORITY_VANILLA_FIX  = 100, /* retail bug fixes */
    HOOK_PRIORITY_DATA_MOD     = 200, /* balance and record overrides */
    HOOK_PRIORITY_BEHAVIOR_MOD = 300, /* gameplay rule interceptors */
    HOOK_PRIORITY_PLAYER_QOL   = 400, /* player-facing options and tuning */
    HOOK_PRIORITY_OBSERVER     = 900  /* read-only telemetry and observers */
} Bof3HookPriority;

typedef enum Bof3HookTier {
    HOOK_TIER_STABLE       = 0,
    HOOK_TIER_EXPERIMENTAL = 1,
    HOOK_TIER_INTERNAL     = 2
} Bof3HookTier;

enum Bof3HookFlags {
    HOOK_FLAG_NONE       = 0u,
    HOOK_FLAG_BASE       = 1u << 0,
    HOOK_FLAG_ROW        = 1u << 1,
    HOOK_FLAG_EVENT      = 1u << 2,
    HOOK_FLAG_VALUE      = 1u << 3,
    HOOK_FLAG_FUNC       = 1u << 4,
    HOOK_FLAG_CAP        = 1u << 5,
    HOOK_FLAG_FIX        = 1u << 6,
    HOOK_FLAG_FEATURE    = 1u << 7,
    HOOK_FLAG_CANCELABLE = 1u << 8,
    HOOK_FLAG_HAS_RANGE  = 1u << 9,
    HOOK_FLAG_APPLY_BOOT = 1u << 10,
    HOOK_FLAG_APPLY_AREA = 1u << 11
};

/* Request payload for Primitive 1: Table/Data base indirection and row overlays. */
typedef struct Bof3HookBaseRequest {
    u16                  id;
    u16                  flags;
    const char*          key;
    const volatile void* default_base;
    const void**         out_rows;
    u32*                 out_count;
} Bof3HookBaseRequest;

/* Mutable invocation frame for Primitive 3: Priority-Ordered Interceptors. */
typedef struct Bof3HookInvocation {
    u16         id;
    u16         flags;
    u8          arg_count;
    s64         value;
    s32         result;
    const char* key;
    const s64*  args;
} Bof3HookInvocation;

/* One priority-ordered interceptor entry registered by an external consumer. */
typedef struct Bof3HookInterceptor {
    s32   priority;
    void* user_context;
    Bof3HookVerdict (*run)(void* user_context, Bof3HookInvocation* call);
} Bof3HookInterceptor;

/* External host vtable plugging into the three minimal IoC primitives. */
typedef struct Bof3HookProvider {
    u32   abi_version;
    void* user_context;
    void* (*resolve_base)(void* user_context, const Bof3HookBaseRequest* request);
    Bof3HookVerdict (*emit_event)(void* user_context, u16 id, u8 arg_count, const s64* args);
    Bof3HookVerdict (*intercept)(void* user_context, Bof3HookInvocation* call);
} Bof3HookProvider;

/* Self-describing metadata for one registered BOF3 domain hook (zero consumer coupling). */
typedef struct Bof3HookDescriptor {
    u16         id;
    u8          type;
    u8          tier;
    u8          since;
    u8          arg_count;
    u16         flags;
    s32         range_min;
    s32         range_max;
    const char* name;
    const char* api;
    const char* symbol;
} Bof3HookDescriptor;

/* Opaque live-state handle bundle for external consumers reading or mutating game state. */
typedef struct Bof3StateView {
    u32   abi_version;
    u32   actor_capacity;
    void* save_data;
    void* scenario_state;
    void* script_vars;
    void* field_actors;
    void* spawned_actors;
    void* battle_state;
    void* party_state;
    void* area_state;
    void* camera_state;
} Bof3StateView;

DECOMP_STATIC_ASSERT(bof3_hook_type_count, HOOK_PRIMITIVE_COUNT == 3);
DECOMP_STATIC_ASSERT(bof3_hook_descriptor_complete, sizeof(Bof3HookDescriptor) > 0);
DECOMP_STATIC_ASSERT(bof3_state_view_complete, sizeof(Bof3StateView) > 0);

MOD_HELPER static inline void Bof3Hook_InitStateView(Bof3StateView* view, u32 actor_capacity, void* save_data,
                                                     void* scenario_state, void* script_vars, void* field_actors,
                                                     void* spawned_actors, void* battle_state, void* party_state,
                                                     void* area_state, void* camera_state) {
    if (view == NULL) {
        return;
    }
    view->abi_version    = BOF3_HOOK_ABI_VERSION;
    view->actor_capacity = actor_capacity;
    view->save_data      = save_data;
    view->scenario_state = scenario_state;
    view->script_vars    = script_vars;
    view->field_actors   = field_actors;
    view->spawned_actors = spawned_actors;
    view->battle_state   = battle_state;
    view->party_state    = party_state;
    view->area_state     = area_state;
    view->camera_state   = camera_state;
}

MOD_HELPER static inline int Bof3Hook_StringsEqual(const char* left, const char* right) {
    if (left == NULL || right == NULL) {
        return left == right;
    }
    while (*left != '\0' && *left == *right) {
        left++;
        right++;
    }
    return *left == *right;
}

extern const Bof3HookDescriptor* Bof3Hook_GetDescriptors(size_t* out_count);

MOD_HELPER static inline const Bof3HookDescriptor* Bof3Hook_FindDescriptor(Bof3HookType type, u16 role_flag, u16 id) {
    size_t                    count;
    size_t                    index;
    const Bof3HookDescriptor* descriptors;

    descriptors = Bof3Hook_GetDescriptors(&count);
    for (index = 0; index < count; index++) {
        if (descriptors[index].type == (u8)type && descriptors[index].id == id &&
            (role_flag == HOOK_FLAG_NONE || (descriptors[index].flags & role_flag) != 0u)) {
            return &descriptors[index];
        }
    }
    return NULL;
}

MOD_HELPER static inline const Bof3HookDescriptor* Bof3Hook_FindByApi(const char* api) {
    size_t                    count;
    size_t                    index;
    const Bof3HookDescriptor* descriptors;

    if (api == NULL) {
        return NULL;
    }
    descriptors = Bof3Hook_GetDescriptors(&count);
    for (index = 0; index < count; index++) {
        if (descriptors[index].api != NULL && Bof3Hook_StringsEqual(descriptors[index].api, api)) {
            return &descriptors[index];
        }
    }
    return NULL;
}

/* Executes an array of interceptors in ascending priority order without dynamic allocation. */
MOD_HELPER static inline Bof3HookVerdict Bof3Hook_RunInterceptors(const Bof3HookInterceptor* chain, size_t count,
                                                                  Bof3HookInvocation* call) {
    Bof3HookVerdict outcome;
    s32             last_priority;
    size_t          last_index;
    int             has_last;
    size_t          step;

    if (chain == NULL || call == NULL || count == 0u) {
        return HOOK_CONTINUE;
    }
    outcome       = HOOK_CONTINUE;
    last_priority = 0;
    last_index    = 0u;
    has_last      = 0;
    for (step = 0u; step < count; step++) {
        size_t best_index;
        int    found;
        size_t i;

        best_index = 0u;
        found      = 0;
        for (i = 0u; i < count; i++) {
            if (has_last) {
                if (chain[i].priority < last_priority) {
                    continue;
                }
                if (chain[i].priority == last_priority && i <= last_index) {
                    continue;
                }
            }
            if (!found || chain[i].priority < chain[best_index].priority) {
                best_index = i;
                found      = 1;
            }
        }
        if (!found) {
            break;
        }
        last_priority = chain[best_index].priority;
        last_index    = best_index;
        has_last      = 1;
        if (chain[best_index].run != NULL) {
            Bof3HookVerdict verdict;

            verdict = chain[best_index].run(chain[best_index].user_context, call);
            if (verdict == HOOK_CANCEL) {
                return HOOK_CANCEL;
            }
            if (verdict == HOOK_MODIFY) {
                outcome = HOOK_MODIFY;
            }
        }
    }
    return outcome;
}

MOD_HELPER static inline void* Bof3Hook_DispatchBase(const Bof3HookProvider*    provider,
                                                     const Bof3HookBaseRequest* request) {
    if (request == NULL) {
        return NULL;
    }
    if (provider == NULL || provider->resolve_base == NULL) {
        if (request->out_count != NULL) {
            *request->out_count = 0u;
        }
        return (void*)(uptr)request->default_base;
    }
    return provider->resolve_base(provider->user_context, request);
}

/* Resolves the effective row count of a table through Primitive 1, falling back to default_count. */
MOD_HELPER static inline u32 Bof3Hook_DispatchRowCount(const Bof3HookProvider* provider, u16 id, const char* key,
                                                       const volatile void* default_base, u32 default_count) {
    Bof3HookBaseRequest request;
    u32                 count;

    if (provider == NULL || provider->resolve_base == NULL) {
        return default_count;
    }
    count                = default_count;
    request.id           = id;
    request.flags        = HOOK_FLAG_BASE;
    request.key          = key;
    request.default_base = default_base;
    request.out_rows     = NULL;
    request.out_count    = &count;
    (void)provider->resolve_base(provider->user_context, &request);
    return count != 0u ? count : default_count;
}

MOD_HELPER static inline Bof3HookVerdict Bof3Hook_DispatchEvent(const Bof3HookProvider* provider, u16 id, u8 arg_count,
                                                                const s64* args) {
    if (provider == NULL || provider->emit_event == NULL) {
        return HOOK_CONTINUE;
    }
    return provider->emit_event(provider->user_context, id, arg_count, args);
}

MOD_HELPER static inline Bof3HookVerdict Bof3Hook_DispatchInterceptor(const Bof3HookProvider* provider,
                                                                      Bof3HookInvocation*     call) {
    if (provider == NULL || provider->intercept == NULL || call == NULL) {
        return HOOK_CONTINUE;
    }
    return provider->intercept(provider->user_context, call);
}

/* Resolves a redirected data table base through Primitive 1, falling back to default_base. */
MOD_HELPER static inline void* Bof3Hook_ResolveBase(const Bof3HookProvider* provider, u16 id, const char* key,
                                                    const volatile void* default_base) {
    Bof3HookBaseRequest request;
    void*               resolved;

    if (provider == NULL || provider->resolve_base == NULL) {
        return (void*)(uptr)default_base;
    }
    request.id           = id;
    request.flags        = HOOK_FLAG_BASE;
    request.key          = key;
    request.default_base = default_base;
    request.out_rows     = NULL;
    request.out_count    = NULL;
    resolved             = provider->resolve_base(provider->user_context, &request);
    return resolved != NULL ? resolved : (void*)(uptr)default_base;
}

/* Resolves a single data row through Primitive 1, passing row_index via out_count. */
MOD_HELPER static inline const void* Bof3Hook_ResolveRow(const Bof3HookProvider* provider, u16 id,
                                                         const volatile void* default_row, u32 row_index) {
    Bof3HookBaseRequest request;
    const void*         replacement;
    u32                 index_io;

    if (provider == NULL || provider->resolve_base == NULL) {
        return (const void*)(uptr)default_row;
    }
    replacement          = NULL;
    index_io             = row_index;
    request.id           = id;
    request.flags        = HOOK_FLAG_ROW;
    request.key          = NULL;
    request.default_base = default_row;
    request.out_rows     = &replacement;
    request.out_count    = &index_io;
    (void)provider->resolve_base(provider->user_context, &request);
    return replacement != NULL ? replacement : (const void*)(uptr)default_row;
}

/* Emits a domain event through Primitive 2; returns 1 when canceled, 0 otherwise. */
MOD_HELPER static inline s32 Bof3Hook_EmitEventArgs(const Bof3HookProvider* provider, u16 id, u8 arg_count,
                                                    const s64* args) {
    return Bof3Hook_DispatchEvent(provider, id, arg_count, arg_count != 0u ? args : NULL) == HOOK_CANCEL ? 1 : 0;
}

/* Runs a priority-ordered value interceptor through Primitive 3 and returns the resulting value. */
MOD_HELPER static inline s64 Bof3Hook_InterceptValue(const Bof3HookProvider* provider, u16 id, s64 value, u8 arg_count,
                                                     const s64* args) {
    Bof3HookInvocation call;

    if (provider == NULL || provider->intercept == NULL) {
        return value;
    }
    call.id        = id;
    call.flags     = HOOK_FLAG_VALUE;
    call.arg_count = arg_count;
    call.value     = value;
    call.result    = 0;
    call.key       = NULL;
    call.args      = arg_count != 0u ? args : NULL;
    (void)provider->intercept(provider->user_context, &call);
    return call.value;
}

/* Runs a priority-ordered gameplay cap interceptor through Primitive 3. */
MOD_HELPER static inline s64 Bof3Hook_InterceptCap(const Bof3HookProvider* provider, u16 id, const char* key,
                                                   s64 default_val) {
    Bof3HookInvocation call;

    if (provider == NULL || provider->intercept == NULL) {
        return default_val;
    }
    call.id        = id;
    call.flags     = HOOK_FLAG_CAP;
    call.arg_count = 0u;
    call.value     = default_val;
    call.result    = 0;
    call.key       = key;
    call.args      = NULL;
    (void)provider->intercept(provider->user_context, &call);
    return call.value;
}

/* Runs a priority-ordered fix or feature toggle interceptor through Primitive 3. */
MOD_HELPER static inline s32 Bof3Hook_InterceptToggle(const Bof3HookProvider* provider, u16 id, u16 role_flag) {
    Bof3HookInvocation call;

    if (provider == NULL || provider->intercept == NULL) {
        return 0;
    }
    call.id        = id;
    call.flags     = role_flag;
    call.arg_count = 0u;
    call.value     = 0;
    call.result    = 0;
    call.key       = NULL;
    call.args      = NULL;
    (void)provider->intercept(provider->user_context, &call);
    return call.value != 0 ? 1 : 0;
}

/* Runs a priority-ordered function interceptor through Primitive 3; returns 1 when canceled. */
MOD_HELPER static inline s32 Bof3Hook_InterceptFunc(const Bof3HookProvider* provider, u16 id, s32* out_result,
                                                    u8 arg_count, const s64* args) {
    Bof3HookInvocation call;
    Bof3HookVerdict    verdict;

    if (provider == NULL || provider->intercept == NULL) {
        return 0;
    }
    call.id        = id;
    call.flags     = HOOK_FLAG_FUNC;
    call.arg_count = arg_count;
    call.value     = 0;
    call.result    = 0;
    call.key       = NULL;
    call.args      = arg_count != 0u ? args : NULL;
    verdict        = provider->intercept(provider->user_context, &call);
    if (verdict == HOOK_CANCEL) {
        if (out_result != NULL) {
            *out_result = call.result;
        }
        return 1;
    }
    return 0;
}

  #ifdef __cplusplus
}
  #endif

#else /* MATCHING */

typedef struct Bof3StateView Bof3StateView;

  #define Bof3Hook_InitStateView(view, cap, save, scen, vars, actors, spawned, battle, party, area, cam) ((void)(view))

#endif /* !MATCHING */

#endif /* HOOKS_BOF3_HOOK_ABI_H */
