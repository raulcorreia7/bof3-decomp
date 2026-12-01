/* area057: one source file; the bytes show no boundary inside this image. */
#include "area057_13.h"

#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.h"

/* Area_ClaimPartySlot0Type2 */
/* Area_ClaimPartySlot0Type2 */
MATCH static void Area_ClaimPartySlot0Type2(void) {
    Area_ClaimPartyActor(0, D_801F4B08, 2);
}

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
MATCH static void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, D_801F4B10, 4);
}

MATCH static void Area_PauseBGM(void) {
    SND_BGMPause(g_SndBGMId);
}

MATCH static void Area_ResumeBGM(void) {
    SND_BGMResume(g_SndBGMId);
}
