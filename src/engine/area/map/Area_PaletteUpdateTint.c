#include "engine/slus/slus.h"

/* Unless bit 0 of g_ScenarioState.flags_01 is set, re-tints the palette working copy via Area_PaletteApplyTint (row seeds 0xFFFF and 0xFFF, the cue in delta as the red/green/blue delta) and walks the palette record list g_AreaMapBundle.record_list_offset through Area_PaletteCycle, which marks the palette dirty. */
MATCH void Area_PaletteUpdateTint(s32 delta) {
    if ((g_ScenarioState.flags_01 & 0x1) == 0) {
        Area_PaletteApplyTint(0xFFFF, 0xFFF, delta, delta, delta);
        Area_PaletteCycle();
    }
}
