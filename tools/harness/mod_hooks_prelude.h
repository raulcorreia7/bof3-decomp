/* A host prelude that turns on the mod hooks with identity stubs, for a non-matching compile
 * check after configuring build/cmake with the standalone host headers.
 *   cmake -G Ninja -B build/native-hooks -S . \
 *     -DBOF3_DECOMP_NATIVE_PSYQ_INCLUDE_DIRS="$PWD/build/cmake/native/psyq" \
 *     -DBOF3_DECOMP_NATIVE_PRELUDE="$PWD/tools/harness/mod_hooks_prelude.h"
 *   cmake --build build/native-hooks --target native_game
 * Each stub passes the id and every context value to a call, so a site with a wrong or missing
 * name fails to compile, and HOOK_UPDATE assigns to prove its argument is an lvalue. */
#ifndef MOD_HOOKS_PRELUDE_H
#define MOD_HOOKS_PRELUDE_H

static int ModHooks_Seen(int id, ...) {
    return id < 0;
}

#define HOOK_VALUE(id, value, ...)            ((void)ModHooks_Seen((id), ##__VA_ARGS__), (value))
#define HOOK_EVENT(id, ...)                   ModHooks_Seen((id), ##__VA_ARGS__)
#define HOOK_FIX(id)                          ModHooks_Seen((id))
#define HOOK_FEATURE(id)                      ModHooks_Seen((id))
#define HOOK_ROW(id, row, index)              ((void)ModHooks_Seen((id), (index)), (row))
#define HOOK_FUNC_CALL(id, result, ...)       ModHooks_Seen((id), (result), ##__VA_ARGS__)
#define HOOK_OVERLAY_DISPATCH(overlay_id, fn) ((void)ModHooks_Seen((int)(overlay_id)), (fn))
#define HOOK_SCRIPT_OPCODE(ctx, op)           ModHooks_Seen((int)(op), (ctx))
#define HOOK_TABLE_BASE(name, default_base)   ((void)ModHooks_Seen(0, #name), (default_base))
#define HOOK_TABLE_COUNT(name, default_count) ((void)ModHooks_Seen(0, #name), (default_count))
#define HOOK_CAP(name, default_val)           ((void)ModHooks_Seen(0, #name), (default_val))

#endif /* MOD_HOOKS_PRELUDE_H */
