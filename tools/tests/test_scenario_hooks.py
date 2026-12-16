"""Check what the flag set and dialogue choice hooks report and change."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

FLAG = r"""
static int fired, seen;
#define HOOK_EVENT(id, bits, bit) (fired++, seen = (bit), 0)
#include "engine/sys/flags/flags.c"

int main(void) {
    static u8 bits[64];

    SYS_SetFlag(bits, 0x10A);
    if (bits[1] != 4 || seen != 0x0A) return 1;
    /* A bit already set reports again. */
    SYS_SetFlag(bits, 0x0A);
    return fired != 2;
}
"""

CHOICE = r"""
static int calls;
static int Choose(int row, int step, int last) {
    calls++;
    return step == 0x80 ? last - row : row;
}
#define HOOK_VALUE(id, row, step, last) Choose(row, step, last)
#include "engine/ui/message/ui_message_dispatch_answer_step.c"
#include "engine/ui/message/ui_message_run_step_close_choice.c"

MessageState g_UIMessageState;
static int answered;
void UI_MessageDispatchStep(void) { answered = g_UIMessageWindow.selection_index; }

static int confirm(void (*handler)(void)) {
    calls = 0;
    g_UIMessageWindow.step_id = 0x80;
    g_UIMessageWindow.last_row = 3;
    g_UIMessageWindow.selection_index = 1;
    handler();
    return calls != 1 || answered != 2;
}

int main(void) {
    return confirm(UI_MessageDispatchAnswerStep) || confirm(UI_MessageUpdateStepCloseChoice);
}
"""

# The globals each site touches and its probe does not check, stubbed without their types.
STUBS = {
    FLAG: "",
    CHOICE: "g_UIMessagePhase g_AreaLoads g_GameArea g_UIPanelTasks",
}


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize("probe", [FLAG, CHOICE], ids=["flag", "choice"])
def test_scenario_hook_sites(tmp_path: Path, probe: str) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "probe"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Iinclude"
    )
    stubs = tmp_path / "stubs.c"
    stubs.write_text(
        "".join(f"long {name}[0x4000];\n" for name in STUBS[probe].split())
    )
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            "-isystem",
            str(sdk),
            "-o",
            str(binary),
            str(stubs),
            "-xc",
            "-",
        ],
        input=probe,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
