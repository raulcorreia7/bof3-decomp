/* area057: one source file; the bytes show no boundary inside this image. */
#include "area057_13.h"

/* func_801F2C04 */
MATCH static void UI_MessageAnswerSet(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}

/* Area_ClaimPartySlot0Type2 */
/* Area_ClaimPartySlot0Type2 */
/* func_801F2C30 */
MATCH static void Area_ClaimPartySlot0Type2(void) {
    Area_ClaimPartyActor(0, D_801F4B08, 2);
}

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F2CB0 */
MATCH static void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, D_801F4B10, 4);
}

/* func_801F2D30 */
MATCH static void Area_PauseBGM(void) {
    SND_BGMPause(g_SndBGMId);
}

/* func_801F2D58 */
MATCH static void Area_ResumeBGM(void) {
    SND_BGMResume(g_SndBGMId);
}
