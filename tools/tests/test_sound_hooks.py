"""Check what the BGM track and sound effect hooks report and change."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

# Native builds read the scratchpad and the arenas at their PS1 addresses; the probe backs them with
# zeroed memory. HOOK_VALUE takes no context, so a zero-context HOOK_UPDATE must expand without a
# trailing comma.
PROBE = r"""
extern __UINTPTR_TYPE__ TestAddress(unsigned long);
#define PSX_ADDR(address) TestAddress(address)
static int filtered, played;
#define HOOK_VALUE(id, track) (filtered++, (track) == 3 ? 7 : (track))
#define HOOK_EVENT(id, se) (played = (se), 0)
#include "engine/sound/sound.c"

static u32 scratch[0x100], arena[0x4000];
uptr TestAddress(unsigned long address) {
    if (address - SCRATCH_PAD < sizeof(scratch)) return (uptr)scratch + (address - SCRATCH_PAD);
    return (uptr)arena;
}

static void Reader(void) {}
PORT(const) Callback g_SndSEReaders[SND_BANK_COUNT] = {0, Reader};

int main(void) {
    SND_BGMPlay(3, 0, 0);
    if (filtered != 1 || g_SaveData.snd_bgm_id != 7) return 1;
    SND_BGMPlay(GAME_NONE, 0, 0);
    if (filtered != 1) return 2;
    SND_SEPlay(0x0105);
    return played != 0x0105;
}
"""

# The calls and globals the probe reaches and does not check, stubbed without their types.
CALLS = "SsSepPlay SsSepSetCrescendo SsSepSetVol SsSepStop SsUtKeyOnV SsUtSetDetVVol"
SE_LAYER_FIELDS = (
    "Fine KeyedVoice Note Pan Program SPUVoice Tone VolumeL VolumeR".split()
)
DATA = " ".join(
    [
        "g_SndSEFirstPlayFlag D_8018B418 D_8018B41A g_BGMTracks g_SaveData g_SelectionSepSlots g_SelectionSequences g_SndBGMCueLevel",
        "g_SndSEBank g_SndSELastRetrigger g_SndSELastVoice g_SndSELayers g_SndSERecord",
        "g_SndSERetrigger g_SndSEUseVolume g_SndSEVABId g_SndSEVolumeL g_SndSEVolumeR g_SndVoiceStatus g_SelectionEffectVoices",
        *(
            f"g_SndSELayer{layer}{field}"
            for layer in range(4)
            for field in SE_LAYER_FIELDS
        ),
    ]
)


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_sound_hook_sites(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "probe"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Isrc -Iinclude"
    )
    stubs = tmp_path / "stubs.c"
    stubs.write_text(
        "".join(f"long {name}() {{ return 0; }}\n" for name in CALLS.split())
        + "".join(f"long {name}[0x4000];\n" for name in DATA.split())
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
        input=PROBE,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
