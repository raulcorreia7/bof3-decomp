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
