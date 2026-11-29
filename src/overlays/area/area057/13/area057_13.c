/* area057: one source file; the bytes show no boundary inside this image. */
#include "area057_13.h"

/* func_801F2C04 */
MATCH void UI_MessageAnswerSet(void) {
    g_UIMessageRequest = D_801F4AFC[g_UIMessageChoice];
}

MATCH void func_801F2C30(void) {
    Area_ProbeParty(0, D_801F4B08, 2);
}

MATCH void func_801F2CB0(void) {
    Area_ProbeParty(0, D_801F4B10, 4);
}

/* func_801F2D30 */
MATCH void Area_PauseBGM(void) {
    SND_BGMPause(g_SndBGMId);
}

/* func_801F2D58 */
MATCH void Area_ResumeBGM(void) {
    SND_BGMResume(g_SndBGMId);
}
