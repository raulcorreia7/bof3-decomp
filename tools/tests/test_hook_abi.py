"""Compile and runtime checks for Layer 1 zero-dependency C11 IoC Hook ABI (include/hooks/bof3_hook_abi.h)."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
CC = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")

PROBE_C11 = r"""
#include <assert.h>
#include <string.h>
#include "hooks/bof3_hook_abi.h"
#include "hooks/mods.h"

static void* mock_resolve_base(void* ctx, const Bof3HookBaseRequest* req) {
    static int alt_formations[4];
    static const int dummy_row = 42;
    (void)ctx;
    if ((req->flags & HOOK_FLAG_ROW) != 0u && req->id == HOOK_ROW_ENEMIES) {
        if (req->out_rows != NULL) {
            *req->out_rows = &dummy_row;
        }
        if (req->out_count != NULL) {
            *req->out_count = 1u;
        }
        return (void*)(uptr)req->default_base;
    }
    if ((req->flags & HOOK_FLAG_BASE) != 0u && req->key != NULL && strcmp(req->key, "formations") == 0) {
        if (req->out_count != NULL) {
            *req->out_count = 128u;
        }
        return alt_formations;
    }
    return (void*)(uptr)req->default_base;
}

static Bof3HookVerdict mock_emit_event(void* ctx, u16 id, u8 argc, const s64* args) {
    int* seen = (int*)ctx;
    if (id == HOOK_ABILITY_EFFECT && argc == 3 && args[0] == 7) {
        *seen = 1;
        return HOOK_CANCEL;
    }
    return HOOK_CONTINUE;
}

static Bof3HookVerdict interceptor_qol(void* ctx, Bof3HookInvocation* call) {
    int* order = (int*)ctx;
    order[(*order) + 1] = HOOK_PRIORITY_PLAYER_QOL;
    (*order)++;
    call->value *= 2;
    return HOOK_MODIFY;
}

static Bof3HookVerdict interceptor_fix(void* ctx, Bof3HookInvocation* call) {
    int* order = (int*)ctx;
    order[(*order) + 1] = HOOK_PRIORITY_VANILLA_FIX;
    (*order)++;
    call->value += 10;
    return HOOK_MODIFY;
}

static Bof3HookVerdict interceptor_observer(void* ctx, Bof3HookInvocation* call) {
    int* order = (int*)ctx;
    order[(*order) + 1] = HOOK_PRIORITY_OBSERVER;
    (*order)++;
    (void)call;
    return HOOK_CONTINUE;
}

static Bof3HookVerdict interceptor_canceler(void* ctx, Bof3HookInvocation* call) {
    (void)ctx;
    call->result = 99;
    return HOOK_CANCEL;
}

static Bof3HookVerdict mock_intercept(void* ctx, Bof3HookInvocation* call) {
    Bof3HookInterceptor chain[3];
    /* Intentionally unsorted to verify ascending priority ordering. */
    chain[0].priority     = HOOK_PRIORITY_OBSERVER;
    chain[0].user_context = ctx;
    chain[0].run          = interceptor_observer;
    chain[1].priority     = HOOK_PRIORITY_PLAYER_QOL;
    chain[1].user_context = ctx;
    chain[1].run          = interceptor_qol;
    chain[2].priority     = HOOK_PRIORITY_VANILLA_FIX;
    chain[2].user_context = ctx;
    chain[2].run          = interceptor_fix;
    return Bof3Hook_RunInterceptors(chain, 3u, call);
}

int main(void) {
    size_t count = 0;
    const Bof3HookDescriptor* all = Bof3Hook_GetDescriptors(&count);
    const Bof3HookDescriptor* d;
    int seen_event = 0;
    int order_log[8] = {0};
    int default_buf = 0;
    const void* rows_out = NULL;
    u32 row_count = 0;
    s64 eargs[3] = {7, 1, 99};
    s64 vargs[3] = {1, 2, 3};
    Bof3HookBaseRequest req;
    Bof3HookInvocation call;
    Bof3HookProvider provider;
    Bof3HookInterceptor cancel_chain[2];

    assert(BOF3_HOOK_ABI_VERSION == 1u);
    assert(HOOK_PRIMITIVE_COUNT == 3);
    assert(HOOK_PRIORITY_VANILLA_FIX == 100);
    assert(HOOK_PRIORITY_DATA_MOD == 200);
    assert(HOOK_PRIORITY_BEHAVIOR_MOD == 300);
    assert(HOOK_PRIORITY_PLAYER_QOL == 400);
    assert(HOOK_PRIORITY_OBSERVER == 900);
    assert(all != NULL && count > 100);

    /* Verify all 7 new unblock seams are self-described across the 3 IoC primitives. */
    d = Bof3Hook_FindByApi("battle.encounter_build");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_INTERCEPTOR && (d->flags & HOOK_FLAG_FUNC) != 0u &&
           d->id == HOOK_FUNC_AREA_ENCOUNTER_BUILD && d->arg_count == 2);

    d = Bof3Hook_FindByApi("field.area_load");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_INTERCEPTOR && (d->flags & HOOK_FLAG_FUNC) != 0u &&
           d->id == HOOK_FUNC_GAME_AREA_LOAD && d->arg_count == 4);

    d = Bof3Hook_FindByApi("battle.ability_effect");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_EVENT && (d->flags & HOOK_FLAG_CANCELABLE) != 0u &&
           d->id == HOOK_ABILITY_EFFECT && d->arg_count == 3);

    d = Bof3Hook_FindByApi("row.enemies");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_DATA && (d->flags & HOOK_FLAG_ROW) != 0u &&
           (d->flags & HOOK_FLAG_APPLY_AREA) != 0u && d->id == HOOK_ROW_ENEMIES &&
           strcmp(d->symbol, "ENCOUNTER_ENEMIES") == 0);

    d = Bof3Hook_FindByApi("row.formations");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_DATA && (d->flags & HOOK_FLAG_ROW) != 0u &&
           (d->flags & HOOK_FLAG_APPLY_AREA) != 0u && d->id == HOOK_ROW_FORMATIONS &&
           strcmp(d->symbol, "ENCOUNTER_FORMATIONS") == 0);

    d = Bof3Hook_FindByApi("row.dragon_forms");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_DATA && (d->flags & HOOK_FLAG_ROW) != 0u &&
           (d->flags & HOOK_FLAG_APPLY_AREA) != 0u && d->id == HOOK_ROW_DRAGON_FORMS &&
           strcmp(d->symbol, "g_DragonFormStats") == 0);

    d = Bof3Hook_FindByApi("cap.ap");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_INTERCEPTOR && (d->flags & HOOK_FLAG_CAP) != 0u &&
           d->id == HOOK_CAP_AP && strcmp(d->symbol, "ap") == 0);

    d = Bof3Hook_FindByApi("cap.stat");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_INTERCEPTOR && (d->flags & HOOK_FLAG_CAP) != 0u &&
           d->id == HOOK_CAP_STAT && strcmp(d->symbol, "stat") == 0);

    d = Bof3Hook_FindByApi("cap.level");
    assert(d != NULL && d->type == HOOK_PRIMITIVE_INTERCEPTOR && (d->flags & HOOK_FLAG_CAP) != 0u &&
           d->id == HOOK_CAP_LEVEL && strcmp(d->symbol, "level") == 0);

    assert(Bof3Hook_FindDescriptor(HOOK_PRIMITIVE_INTERCEPTOR, HOOK_FLAG_FUNC, HOOK_FUNC_AREA_ENCOUNTER_BUILD) ==
           Bof3Hook_FindByApi("battle.encounter_build"));

    /* Verify Wave 1 complete-coverage table/data surfaces. */
    assert(Bof3Hook_FindByApi("table.gene_ap_costs") != NULL);
    assert(Bof3Hook_FindByApi("table.dragon_recipes") != NULL);
    assert(Bof3Hook_FindByApi("table.dragon_palettes") != NULL);
    assert(Bof3Hook_FindByApi("table.gene_affinities") != NULL);
    assert(Bof3Hook_FindByApi("table.dragon_combo_abilities") != NULL);
    assert(Bof3Hook_FindByApi("table.dragon_form_abilities") != NULL);
    assert(Bof3Hook_FindByApi("table.area_loads") != NULL);
    assert(Bof3Hook_FindByApi("table.world_map_regions") != NULL);
    assert(Bof3Hook_FindByApi("table.world_map_destinations") != NULL);
    assert(Bof3Hook_FindByApi("table.world_map_battlefields") != NULL);
    assert(Bof3Hook_FindByApi("table.scenario_handlers") != NULL);
    assert(Bof3Hook_FindByApi("table.area_music") != NULL);
    assert(Bof3Hook_FindByApi("table.area_messages") != NULL);
    assert(Bof3Hook_FindByApi("table.fishing_rods") != NULL);
    assert(Bof3Hook_FindByApi("table.fishing_lures") != NULL);
    assert(Bof3Hook_FindByApi("table.fishing_species") != NULL);
    assert(Bof3Hook_FindByApi("table.fishing_trades") != NULL);
    assert(Bof3Hook_FindByApi("table.fairy_village") != NULL);
    assert(Bof3Hook_FindByApi("table.fairy_gifts") != NULL);
    assert(Bof3Hook_FindByApi("table.fairy_explore_rolls") != NULL);
    assert(Bof3Hook_FindByApi("table.battle_learn_odds") != NULL);
    assert(Bof3Hook_FindByApi("table.encounter_spawn_offsets") != NULL);
    assert(Bof3Hook_FindByApi("row.area_loads") != NULL);
    assert(Bof3Hook_FindByApi("row.fishing_trades") != NULL);
    assert(Bof3Hook_FindByApi("row.fairy_gifts") != NULL);
    assert(HOOK_TABLE_COUNT(formations, 64u) == 64u);

    /* Verify Wave 2 live state, world, and migrated legacy hook descriptors. */
    assert(Bof3Hook_FindByApi("field.actor_spawn") != NULL);
    assert(Bof3Hook_FindByApi("field.actor_despawn") != NULL);
    assert(Bof3Hook_FindByApi("field.warp_request") != NULL);
    assert(Bof3Hook_FindByApi("field.camera_reset") != NULL);
    assert(Bof3Hook_FindByApi("field.camera_updated") != NULL);
    assert(Bof3Hook_FindByApi("field.route_wait_ticks") != NULL);
    assert(Bof3Hook_FindByApi("field.custom_script_opcode") != NULL);
    assert(Bof3Hook_FindByApi("story.chapter_change") != NULL);
    assert(Bof3Hook_FindByApi("game.frame_tick") != NULL);
    assert(Bof3Hook_FindByApi("game.logo_skip") != NULL);
    assert(Bof3Hook_FindByApi("field.actor_spawn_at") != NULL);
    assert(Bof3Hook_FindByApi("field.request_area_change") != NULL);
    assert(Bof3Hook_FindByApi("field.camera_update") != NULL);
    assert(Bof3Hook_FindByApi("story.script_read_value") != NULL);

    /* Verify Wave 3 formula and mechanic interceptor descriptors. */
    assert(Bof3Hook_FindByApi("battle.turn_speed") != NULL);
    assert(Bof3Hook_FindByApi("battle.ai_target") != NULL);
    assert(Bof3Hook_FindByApi("battle.heal_amount") != NULL);
    assert(Bof3Hook_FindByApi("party.master_enroll") != NULL);
    assert(Bof3Hook_FindByApi("party.master_quit") != NULL);
    assert(Bof3Hook_FindByApi("field.inn_cost") != NULL);
    assert(Bof3Hook_FindByApi("minigame.casino_payout") != NULL);
    assert(Bof3Hook_FindByApi("minigame.fairy_build_power") != NULL);
    assert(Bof3Hook_FindByApi("minigame.fishing_bite_chance") != NULL);
    assert(Bof3Hook_FindByApi("battle.rescale_stats") != NULL);
    assert(Bof3Hook_FindByApi("battle.flag_preemptive_turns") != NULL);
    assert(Bof3Hook_FindByApi("battle.calc_heal") != NULL);
    assert(Bof3Hook_FindByApi("battle.can_party_reprisal") != NULL);
    assert(Bof3Hook_FindByApi("minigame.fairy_sum_build_power") != NULL);
    assert(Bof3Hook_FindByApi("shop.open_buy") != NULL);

    /* Primitive 1: Table/Data base indirection + row lookup. */
    memset(&req, 0, sizeof(req));
    req.flags        = HOOK_FLAG_BASE;
    req.key          = "formations";
    req.default_base = &default_buf;
    assert(Bof3Hook_DispatchBase(NULL, &req) == &default_buf);

    provider.abi_version  = BOF3_HOOK_ABI_VERSION;
    provider.user_context = &seen_event;
    provider.resolve_base = mock_resolve_base;
    provider.emit_event   = mock_emit_event;
    provider.intercept    = mock_intercept;

    assert(Bof3Hook_DispatchBase(&provider, &req) != &default_buf);
    assert(Bof3Hook_DispatchRowCount(NULL, HOOK_BASE_FORMATIONS, "formations", &default_buf, 64u) == 64u);
    assert(Bof3Hook_DispatchRowCount(&provider, HOOK_BASE_FORMATIONS, "formations", &default_buf, 64u) == 128u);
    assert(Bof3Hook_DispatchRowCount(&provider, HOOK_BASE_ITEMS, "items", &default_buf, 96u) == 96u);

    memset(&req, 0, sizeof(req));
    req.id           = HOOK_ROW_ENEMIES;
    req.flags        = HOOK_FLAG_ROW;
    req.default_base = &default_buf;
    req.out_rows     = &rows_out;
    req.out_count    = &row_count;
    assert(Bof3Hook_DispatchBase(&provider, &req) == &default_buf && row_count == 1u && rows_out != NULL);

    /* Primitive 2: Domain Events (CONTINUE vs CANCEL). */
    assert(Bof3Hook_DispatchEvent(NULL, HOOK_ABILITY_EFFECT, 3u, eargs) == HOOK_CONTINUE);
    assert(Bof3Hook_DispatchEvent(&provider, HOOK_ABILITY_EFFECT, 3u, eargs) == HOOK_CANCEL && seen_event == 1);

    /* Primitive 3: Priority-Ordered Interceptors (100 -> 400 -> 900; (50 + 10) * 2 = 120). */
    provider.user_context = order_log;
    memset(&call, 0, sizeof(call));
    call.id        = HOOK_DAMAGE;
    call.flags     = HOOK_FLAG_VALUE;
    call.arg_count = 3u;
    call.value     = 50;
    call.args      = vargs;
    assert(Bof3Hook_DispatchInterceptor(NULL, &call) == HOOK_CONTINUE && call.value == 50);
    assert(Bof3Hook_DispatchInterceptor(&provider, &call) == HOOK_MODIFY);
    assert(call.value == 120);
    assert(order_log[0] == 3 && order_log[1] == HOOK_PRIORITY_VANILLA_FIX &&
           order_log[2] == HOOK_PRIORITY_PLAYER_QOL && order_log[3] == HOOK_PRIORITY_OBSERVER);

    /* CANCEL at BEHAVIOR_MOD (300) short-circuits PLAYER_QOL (400). */
    cancel_chain[0].priority     = HOOK_PRIORITY_PLAYER_QOL;
    cancel_chain[0].user_context = order_log;
    cancel_chain[0].run          = interceptor_qol;
    cancel_chain[1].priority     = HOOK_PRIORITY_BEHAVIOR_MOD;
    cancel_chain[1].user_context = NULL;
    cancel_chain[1].run          = interceptor_canceler;
    call.value                   = 50;
    call.result                  = 0;
    assert(Bof3Hook_RunInterceptors(cancel_chain, 2u, &call) == HOOK_CANCEL);
    assert(call.value == 50 && call.result == 99);

    return 0;
}
"""

PROBE_MATCHING = r"""
#include "hooks/bof3_hook_abi.h"

int check_matching_version(void) {
    return (int)BOF3_HOOK_ABI_VERSION;
}
"""

PROBE_UNIFIED_PROVIDER = r"""
#include <assert.h>
#include <string.h>

struct Bof3HookProvider;
static const struct Bof3HookProvider* test_get_provider(void);
#define BOF3_HOOK_ABI_PROVIDER (test_get_provider())

#include "hooks/bof3_hook_abi.h"
#include "hooks/mods.h"
#include "hooks/gameplay.h"
#include "hooks/runtime.h"

static Bof3HookProvider g_provider;

static const Bof3HookProvider* test_get_provider(void) {
    return &g_provider;
}

typedef struct UnifiedState {
    int frame_ticks;
    int camera_resets;
    int custom_opcodes;
    int pointer_events;
    int alt_items[4];
    int replacement_row;
} UnifiedState;

static void* unified_resolve_base(void* ctx, const Bof3HookBaseRequest* req) {
    UnifiedState* st = (UnifiedState*)ctx;
    if ((req->flags & HOOK_FLAG_BASE) != 0u && req->key != NULL && strcmp(req->key, "items") == 0) {
        if (req->out_count != NULL) {
            *req->out_count = 120u;
        }
        return st->alt_items;
    }
    if ((req->flags & HOOK_FLAG_ROW) != 0u && req->id == HOOK_ROW_ITEMS && req->out_count != NULL &&
        *req->out_count == 3u) {
        if (req->out_rows != NULL) {
            *req->out_rows = &st->replacement_row;
        }
        return (void*)(uptr)req->default_base;
    }
    return (void*)(uptr)req->default_base;
}

static Bof3HookVerdict unified_emit_event(void* ctx, u16 id, u8 argc, const s64* args) {
    UnifiedState* st = (UnifiedState*)ctx;
    if (id == HOOK_FRAME_TICK && argc == 0u) {
        st->frame_ticks++;
        return HOOK_CONTINUE;
    }
    if (id == HOOK_CAMERA_RESET && argc == 0u) {
        st->camera_resets++;
        return HOOK_CONTINUE;
    }
    if (id == HOOK_CUSTOM_SCRIPT_OPCODE && argc == 2u && args[1] == 0xFE) {
        st->custom_opcodes++;
        return HOOK_CANCEL;
    }
    if (id == HOOK_STATS && argc == 1u && args[0] != 0) {
        st->pointer_events++;
        return HOOK_CONTINUE;
    }
    if (id == HOOK_WARP_REQUEST && argc == 4u && args[0] == 99) {
        return HOOK_CANCEL;
    }
    return HOOK_CONTINUE;
}

static Bof3HookVerdict unified_intercept(void* ctx, Bof3HookInvocation* call) {
    (void)ctx;
    if ((call->flags & HOOK_FLAG_VALUE) != 0u) {
        if (call->id == HOOK_DAMAGE && call->arg_count == 3u) {
            call->value = call->value + call->args[0] + call->args[1] + call->args[2];
            return HOOK_MODIFY;
        }
        if (call->id == HOOK_LOGO_SKIP) {
            call->value = 1;
            return HOOK_MODIFY;
        }
        if (call->id == HOOK_ROUTE_WAIT_TICKS) {
            call->value = call->value * 2;
            return HOOK_MODIFY;
        }
    }
    if ((call->flags & HOOK_FLAG_CAP) != 0u && call->key != NULL && strcmp(call->key, "ap") == 0) {
        call->value = 9999;
        return HOOK_MODIFY;
    }
    if ((call->flags & HOOK_FLAG_FIX) != 0u && call->id == HOOK_FIX_ITEM_ROLLBACK) {
        call->value = 1;
        return HOOK_MODIFY;
    }
    if ((call->flags & HOOK_FLAG_FUNC) != 0u && call->id == HOOK_FUNC_SCRIPT_READ_VALUE && call->arg_count == 1u &&
        call->args[0] == 7) {
        call->result = 42;
        return HOOK_CANCEL;
    }
    return HOOK_CONTINUE;
}

static s32 probe_script_read(u32 test_type) {
    HOOK_FUNC(HOOK_FUNC_SCRIPT_READ_VALUE, s32, test_type);
    return -1;
}

int main(void) {
    UnifiedState  st;
    Bof3StateView view;
    int           dummy_save = 1;
    int           default_items[2] = {10, 20};
    int           default_row = 5;
    s32           hp_val = 100;

    memset(&st, 0, sizeof(st));
    st.replacement_row     = 777;
    g_provider.abi_version = BOF3_HOOK_ABI_VERSION;
    g_provider.user_context = &st;
    g_provider.resolve_base = unified_resolve_base;
    g_provider.emit_event   = unified_emit_event;
    g_provider.intercept    = unified_intercept;

    assert(HOOK_PROVIDER_ENABLED == 1);
    assert(HOOK_TABLE_BASE_ENABLED == 1);
    assert(HOOK_TABLE_COUNT_ENABLED == 1);

    /* Primitive 1: table base, table count, row resolution. */
    assert(HOOK_TABLE_BASE(items, default_items) == st.alt_items);
    assert(HOOK_TABLE_COUNT(items, 96u) == 120u);
    assert(*(const int*)HOOK_ROW(HOOK_ROW_ITEMS, &default_row, 3u) == 777);
    assert(*(const int*)HOOK_ROW(HOOK_ROW_ITEMS, &default_row, 1u) == 5);

    /* Primitive 2: events (0-arg, pointer-arg, cancelable) + migrated legacy runtime/gameplay hooks. */
    HOOK_FRAME_BOUNDARY();
    HOOK_FIELD_CAMERA_RESET();
    assert(st.frame_ticks == 1 && st.camera_resets == 1);
    assert(HOOK_SCRIPT_OPCODE(&dummy_save, 0xFE) == 1 && st.custom_opcodes == 1);
    assert(HOOK_SCRIPT_OPCODE(&dummy_save, 0x01) == 0);
    assert(HOOK_EVENT(HOOK_STATS, &dummy_save) == 0 && st.pointer_events == 1);
    assert(HOOK_EVENT(HOOK_WARP_REQUEST, 99, 10, 20, 1) == 1);
    assert(HOOK_EVENT(HOOK_WARP_REQUEST, 5, 10, 20, 1) == 0);

    /* Primitive 3: value, update, cap, fix, func, and migrated legacy value hooks. */
    assert(HOOK_VALUE(HOOK_DAMAGE, 50, 1, 2, 3) == 56);
    HOOK_UPDATE(HOOK_DAMAGE, hp_val, 2, 3, 5);
    assert(hp_val == 110);
    assert(HOOK_LOGO_MOVIE() == 1);
    assert(HOOK_ROUTE_WAIT(6) == 12);
    assert(HOOK_CAP(ap, 999) == 9999);
    assert(HOOK_FIX(HOOK_FIX_ITEM_ROLLBACK) == 1);
    assert(probe_script_read(7) == 42);
    assert(probe_script_read(2) == -1);

    /* Live state handle view. */
    Bof3Hook_InitStateView(&view, 64u, &dummy_save, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
    assert(view.abi_version == BOF3_HOOK_ABI_VERSION && view.actor_capacity == 64u && view.save_data == &dummy_save);

    return 0;
}
"""


@pytest.mark.skipif(CC is None, reason="no host C compiler")
def test_hook_abi_c11_descriptors_and_dispatch(tmp_path: Path) -> None:
    src = tmp_path / "probe_c11.c"
    exe = tmp_path / "probe_c11"
    src.write_text(PROBE_C11)
    subprocess.run(
        [
            CC,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-DMATCHING=0",
            f"-I{ROOT / 'include'}",
            str(src),
            str(ROOT / "src" / "platform" / "native" / "hook_descriptors.c"),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


@pytest.mark.skipif(CC is None, reason="no host C compiler")
def test_hook_abi_matching_zero_overhead(tmp_path: Path) -> None:
    src = tmp_path / "probe_matching.c"
    obj = tmp_path / "probe_matching.o"
    src.write_text(PROBE_MATCHING)
    subprocess.run(
        [
            CC,
            "-std=gnu90",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-DMATCHING=1",
            f"-I{ROOT / 'include'}",
            "-c",
            str(src),
            "-o",
            str(obj),
        ],
        check=True,
    )


@pytest.mark.skipif(CC is None, reason="no host C compiler")
def test_hook_abi_unified_provider_binding(tmp_path: Path) -> None:
    src = tmp_path / "probe_unified.c"
    exe = tmp_path / "probe_unified"
    src.write_text(PROBE_UNIFIED_PROVIDER)
    subprocess.run(
        [
            CC,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-DMATCHING=0",
            f"-I{ROOT / 'include'}",
            str(src),
            str(ROOT / "src" / "platform" / "native" / "hook_descriptors.c"),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


PROBE_WAVE4 = r"""
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uintptr_t uptr;

#include "hooks/bof3_hook_abi.h"

static u16 g_last_base_id = 0xFFFFu;
static u16 g_last_count_id = 0xFFFFu;
static u16 g_last_cap_id = 0xFFFFu;

static void* fake_resolve_base(void* user, const Bof3HookBaseRequest* req) {
    (void)user;
    if (req->out_count != NULL) {
        g_last_count_id = req->id;
        *req->out_count = *req->out_count + 4u;
    } else {
        g_last_base_id = req->id;
    }
    return (void*)(uptr)req->default_base;
}

static Bof3HookVerdict fake_intercept(void* user, Bof3HookInvocation* call) {
    (void)user;
    if ((call->flags & HOOK_FLAG_CAP) != 0u) {
        g_last_cap_id = call->id;
        call->value += 1;
        return HOOK_MODIFY;
    }
    return HOOK_CONTINUE;
}

static const Bof3HookProvider g_wave4_provider = {
    BOF3_HOOK_ABI_VERSION,
    NULL,
    fake_resolve_base,
    NULL,
    fake_intercept,
};

#define BOF3_HOOK_ABI_PROVIDER (&g_wave4_provider)
#include "hooks/mods.h"

int main(void) {
    size_t count = 0;
    const Bof3HookDescriptor* descs = Bof3Hook_GetDescriptors(&count);
    size_t i;
    int saw_boot = 0;
    int saw_area = 0;
    int saw_flag_clear = 0;
    int saw_flag_toggle = 0;
    int dummy = 0;

    for (i = 0; i < count; i++) {
        if ((descs[i].flags & HOOK_FLAG_BASE) != 0u) {
            assert((descs[i].flags & (HOOK_FLAG_APPLY_BOOT | HOOK_FLAG_APPLY_AREA)) != 0u);
            if ((descs[i].flags & HOOK_FLAG_APPLY_BOOT) != 0u) saw_boot++;
            if ((descs[i].flags & HOOK_FLAG_APPLY_AREA) != 0u) saw_area++;
        }
        if (descs[i].api != NULL && strcmp(descs[i].api, "story.flag_clear") == 0) saw_flag_clear = 1;
        if (descs[i].api != NULL && strcmp(descs[i].api, "story.flag_toggle") == 0) saw_flag_toggle = 1;
    }
    assert(saw_boot >= 20);
    assert(saw_area >= 15);
    assert(saw_flag_clear == 1);
    assert(saw_flag_toggle == 1);

    (void)HOOK_TABLE_BASE(formations, &dummy);
    assert(g_last_base_id == HOOK_BASE_FORMATIONS);
    assert(HOOK_TABLE_COUNT(formations, 8u) == 12u);
    assert(g_last_count_id == HOOK_BASE_FORMATIONS);
    assert(HOOK_CAP(enemy_level, 999) == 1000);
    assert(g_last_cap_id == HOOK_CAP_ENEMY_LEVEL);
    return 0;
}
"""


@pytest.mark.skipif(CC is None, reason="no host C compiler")
def test_hook_abi_wave4_concrete_ids_and_lifecycle(tmp_path: Path) -> None:
    src = tmp_path / "probe_wave4.c"
    exe = tmp_path / "probe_wave4"
    src.write_text(PROBE_WAVE4)
    subprocess.run(
        [
            CC,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-DMATCHING=0",
            f"-I{ROOT / 'include'}",
            str(src),
            str(ROOT / "src" / "platform" / "native" / "hook_descriptors.c"),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)
