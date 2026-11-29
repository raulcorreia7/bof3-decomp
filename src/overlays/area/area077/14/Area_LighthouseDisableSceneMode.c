#include "area077_14.h"

/* func_801F5A84 */
MATCH void Area_LighthouseDisableSceneMode(void) {
    g_AreaSceneMode = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}
