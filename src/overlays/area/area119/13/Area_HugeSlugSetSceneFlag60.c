#include "area119_13.h"

/* func_801F4524 */
MATCH void Area_HugeSlugSetSceneFlag60(void) {
    SYS_SetFlag(g_SceneFlags, 60);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}
