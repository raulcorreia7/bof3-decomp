"""Compile and runtime checks for Layer 1 generic C11 Hook ABI (include/hooks/bof3_hook_abi.h)."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
CC = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")

PROBE_C11 = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "hooks/bof3_hook_abi.h"

static int64_t mock_value(void* ctx, uint16_t id, int64_t val, uint8_t argc, const int64_t* args) {
    (void)ctx;
    if (id == HOOK_DAMAGE && argc == 3) {
        return val + args[0] + args[1] + args[2];
    }
    return val;
}

static int mock_event(void* ctx, uint16_t id, uint8_t argc, const int64_t* args) {
    int* seen = (int*)ctx;
    if (id == HOOK_ABILITY_EFFECT && argc == 3 && args[0] == 7) {
        *seen = 1;
        return 1;
    }
    return 0;
}

static int mock_func(void* ctx, uint16_t id, int32_t* out_ret, uint8_t argc, const int64_t* args) {
    (void)ctx;
    if (id == HOOK_FUNC_AREA_ENCOUNTER_BUILD && argc == 2 && out_ret != NULL) {
        *out_ret = (int32_t)(args[0] * 10 + args[1]);
        return 1;
    }
    return 0;
}

static uint32_t mock_rows(void* ctx, uint16_t id, const void** out_rows) {
    static const int dummy_row = 42;
    (void)ctx;
    if (id == HOOK_ROW_ENEMIES && out_rows != NULL) {
        *out_rows = &dummy_row;
        return 1u;
    }
    return 0u;
}

static void* mock_base(void* ctx, const char* key, const volatile void* default_base) {
    static int alt_table[4];
    (void)ctx;
    if (strcmp(key, "formations") == 0) {
        return alt_table;
    }
    return (void*)(uintptr_t)default_base;
}

static int64_t mock_cap(void* ctx, const char* key, int64_t default_val) {
    (void)ctx;
    if (strcmp(key, "ap") == 0) {
        return 9999;
    }
    return default_val;
}

int main(void) {
    size_t count = 0;
    const Bof3HookDescriptor* all = Bof3Hook_GetDescriptors(&count);
    const Bof3HookDescriptor* d;
    int seen_event = 0;
    int32_t func_ret = 0;
    const void* rows_out = NULL;
    int default_buf = 0;
    int64_t vargs[3] = {10, 20, 30};
    int64_t eargs[3] = {7, 1, 99};
    int64_t fargs[2] = {3, 4};

    Bof3HookProvider provider;
    provider.abi_version = BOF3_HOOK_ABI_VERSION;
    provider.user_context = &seen_event;
    provider.filter_value = mock_value;
    provider.emit_event = mock_event;
    provider.invoke_func = mock_func;
    provider.select_rows = mock_rows;
    provider.redirect_base = mock_base;
    provider.resolve_cap = mock_cap;

    assert(BOF3_HOOK_ABI_VERSION == 1u);
    assert(all != NULL && count > 100);

    /* Verify all 7 new unblock seams are self-described in the ABI catalog. */
    d = Bof3Hook_FindByApi("battle.encounter_build");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_FUNC && d->id == HOOK_FUNC_AREA_ENCOUNTER_BUILD && d->arg_count == 2);

    d = Bof3Hook_FindByApi("field.area_load");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_FUNC && d->id == HOOK_FUNC_GAME_AREA_LOAD && d->arg_count == 4);

    d = Bof3Hook_FindByApi("battle.ability_effect");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_EVENT && d->id == HOOK_ABILITY_EFFECT &&
           (d->flags & BOF3_HOOK_FLAG_CANCELABLE) != 0 && d->arg_count == 3);

    d = Bof3Hook_FindByApi("row.enemies");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_ROW && d->id == HOOK_ROW_ENEMIES &&
           (d->flags & BOF3_HOOK_FLAG_APPLY_AREA) != 0 && strcmp(d->symbol, "ENCOUNTER_ENEMIES") == 0);

    d = Bof3Hook_FindByApi("row.formations");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_ROW && d->id == HOOK_ROW_FORMATIONS &&
           (d->flags & BOF3_HOOK_FLAG_APPLY_AREA) != 0 && strcmp(d->symbol, "ENCOUNTER_FORMATIONS") == 0);

    d = Bof3Hook_FindByApi("row.dragon_forms");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_ROW && d->id == HOOK_ROW_DRAGON_FORMS &&
           (d->flags & BOF3_HOOK_FLAG_APPLY_AREA) != 0 && strcmp(d->symbol, "g_DragonFormStats") == 0);

    d = Bof3Hook_FindByApi("cap.ap");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_CAP && d->id == HOOK_CAP_AP && strcmp(d->symbol, "ap") == 0);

    d = Bof3Hook_FindByApi("cap.stat");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_CAP && d->id == HOOK_CAP_STAT && strcmp(d->symbol, "stat") == 0);

    d = Bof3Hook_FindByApi("cap.level");
    assert(d != NULL && d->type == BOF3_HOOK_TYPE_CAP && d->id == HOOK_CAP_LEVEL && strcmp(d->symbol, "level") == 0);

    assert(Bof3Hook_FindDescriptor(BOF3_HOOK_TYPE_FUNC, HOOK_FUNC_AREA_ENCOUNTER_BUILD) ==
           Bof3Hook_FindByApi("battle.encounter_build"));

    /* Null provider falls back cleanly across all 6 generic primitives. */
    assert(Bof3Hook_DispatchValue(NULL, HOOK_DAMAGE, 123, 3, vargs) == 123);
    assert(Bof3Hook_DispatchEvent(NULL, HOOK_ABILITY_EFFECT, 3, eargs) == 0);
    assert(Bof3Hook_DispatchFunc(NULL, HOOK_FUNC_AREA_ENCOUNTER_BUILD, &func_ret, 2, fargs) == 0);
    assert(Bof3Hook_DispatchRows(NULL, HOOK_ROW_ENEMIES, &rows_out) == 0u);
    assert(Bof3Hook_DispatchBase(NULL, "formations", &default_buf) == &default_buf);
    assert(Bof3Hook_DispatchCap(NULL, "ap", 999) == 999);

    /* Populated provider dispatches all 6 generic primitives. */
    assert(Bof3Hook_DispatchValue(&provider, HOOK_DAMAGE, 100, 3, vargs) == 160);
    assert(Bof3Hook_DispatchEvent(&provider, HOOK_ABILITY_EFFECT, 3, eargs) == 1 && seen_event == 1);
    assert(Bof3Hook_DispatchFunc(&provider, HOOK_FUNC_AREA_ENCOUNTER_BUILD, &func_ret, 2, fargs) == 1 && func_ret == 34);
    assert(Bof3Hook_DispatchRows(&provider, HOOK_ROW_ENEMIES, &rows_out) == 1u && rows_out != NULL);
    assert(Bof3Hook_DispatchBase(&provider, "formations", &default_buf) != &default_buf);
    assert(Bof3Hook_DispatchBase(&provider, "items", &default_buf) == &default_buf);
    assert(Bof3Hook_DispatchCap(&provider, "ap", 999) == 9999);
    assert(Bof3Hook_DispatchCap(&provider, "hp", 999) == 999);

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
