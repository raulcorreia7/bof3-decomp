#include "area077_14.h"

/* func_801F5A58 */
MATCH void Area_LighthouseEnableSceneMode(void) {
    g_AreaSceneMode = 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}
