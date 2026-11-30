/* area005: one source file; the bytes show no boundary inside this image. */
#include "area005_13.h"

/* func_801F2C04 */
MATCH static s32 Area_AnswerSelectValue(void) {
    WorldMap_SelectAnswerValue(0xFFFF, 0x64, 0x65);
}

/* func_801F2C44 */
MATCH static void Area_AnswerSelectValue_801F2C44(void) {
    WorldMap_SelectAnswerValue(0xFFFF, 0xC8, 0xC9);
}

/* func_801F2C84 */
MATCH static void Area_AnswerPickMessage(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}

/* func_801F2CB0 */
MATCH static void func_801F2CB0(void) {
    g_UIMessageRequest = D_801F3ADC[g_UIMessageChoice];
}
