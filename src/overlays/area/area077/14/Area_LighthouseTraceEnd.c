#include "area077_14.h"

/* func_801F307C */
MATCH void Area_LighthouseTraceEnd(void) {
    if (SYS_TestFlag(g_SceneFlags, 37)) {
        if (SYS_TestFlag(g_SceneFlags, 38)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x04));
        }
    }
    SYS_ClearFlag(g_SceneFlags, 45);
    Actor_Clear();
}
