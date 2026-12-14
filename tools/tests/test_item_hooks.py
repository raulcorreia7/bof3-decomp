"""Run the item, shop and rest functions against a host that records their events."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HOST = r"""
void Test_Event(int id, int count, const int* args);
#define HOOK_EVENT(id, ...) \
    (Test_Event((id), sizeof((int[]){__VA_ARGS__}) / sizeof(int), (int[]){__VA_ARGS__}), 0)
"""

PROBE = r"""
#include <assert.h>
#include <string.h>
#include "engine/slus/slus.h"

#undef g_ScratchPad
static ScratchPad g_ScratchPad;

#include "engine/party/item/item_add.c"
#include "engine/party/item/item_remove.c"
#include "engine/party/item/item_vital.c"
#include "overlays/menu/shop/00/shop.c"

SaveData g_SaveData;
static u8 ids[INV_SLOTS_PER_CATEGORY];
static u8 counts[INV_SLOTS_PER_CATEGORY];
u8* g_ItemCategoryIds[] = {[ITEM_CATEGORY_WEAPON] = ids};
u8* g_ItemCategoryCounts[] = {[ITEM_CATEGORY_WEAPON] = counts};

u32 Char_ClearStatus(u8 index, u16 mask, u8 mode) { return 0; }
void Char_RebuildStats(Character* record) {}
s32 SYS_TestFlag(void* bits, s32 bit_index) { return 0; }

static int seen[8][4];
static int events;

void Test_Event(int id, int count, const int* args) {
    assert(events < 8 && count <= 3);
    seen[events][0] = id;
    memcpy(&seen[events][1], args, count * sizeof(int));
    events++;
}

static void expect(int index, int id, int first, int second, int third) {
    assert(seen[index][0] == id && seen[index][1] == first);
    assert(seen[index][2] == second && seen[index][3] == third);
}

static void reset(void) {
    events = 0;
    memset(seen, 0, sizeof(seen));
}

int main(void) {
    const int weapon = ITEM_CATEGORY_WEAPON;

    /* A new row and a stacked one report; a capped stack fails and stays quiet. */
    assert(Item_Add(weapon, 5, 2, 0) && Item_Add(weapon, 5, 1, 0));
    counts[0] = ITEM_STACK_MAX;
    assert(!Item_Add(weapon, 5, 1, 0) && events == 2);
    expect(0, HOOK_ITEM_GAINED, weapon, 5, 2);
    expect(1, HOOK_ITEM_GAINED, weapon, 5, 1);

    reset();
    assert(Item_Remove(weapon, 5, 3, 0) && !Item_Remove(weapon, 6, 1, 0) && events == 1);
    expect(0, HOOK_ITEM_REMOVED, weapon, 5, 3);

    reset();
    assert(Item_VitalAdd(7) && events == 1);
    expect(0, HOOK_KEY_ITEM_GAINED, 7, 0, 0);
    memset(g_SaveData.vital_item_ids, 1, sizeof(g_SaveData.vital_item_ids));
    assert(!Item_VitalAdd(8) && events == 1);

    /* The swap inside a bought equip reports its inventory moves too. */
    reset();
    g_SaveData.characters[2].equip.weapon = 9;
    Shop_Equip(2, EQUIP_SLOT_WEAPON, 5);
    assert(events == 3);
    expect(0, HOOK_ITEM_REMOVED, weapon, 5, 1);
    expect(1, HOOK_ITEM_GAINED, weapon, 9, 1);
    expect(2, HOOK_EQUIP_BOUGHT, 2, EQUIP_SLOT_WEAPON, 5);

    reset();
    Shop_RestoreParty(1);
    Shop_RestoreParty(0);
    assert(events == 2);
    expect(0, HOOK_PARTY_REST, 1, 0, 0);
    expect(1, HOOK_PARTY_REST, 0, 0, 0);
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_item_shop_and_rest_events(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    host = tmp_path / "host.h"
    host.write_text(HOST)
    binary = tmp_path / "events"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Iinclude"
    )
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            "-include",
            host,
            "-isystem",
            sdk,
            "src/overlays/menu/shop/00/menu_save_slots.c",
            "-o",
            binary,
            "-xc",
            "-",
        ],
        input=PROBE,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
