#include "area119_13.h"

/* func_801F4554 */
MATCH void Area_HugeSlugClearSceneFlag60(void) {
    SYS_ClearFlag(g_SceneFlags, 60);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}
