#include "commu02_08.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* The commu02 overlay entry: the shared commu step byte selects the handler. */
/* func_801D0C50 */
MATCH void FairyCasino_RunHighLow(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0StepRoutines, D_801F294C);
}

/* func_801D0C8C */
MATCH void FairyCasino_HighLowRunStart(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step0StepRoutines, D_801F294D);
}

/* func_801D0CC8 */
MATCH void FairyCasino_StartBgm(void) {
    u8* cues;
    u8* sequences;
    u8* dst;
    s32 i;
    u8  space = STRING_SPACE;

    i   = 9;
    dst = &g_Commu02Scratch.bytes[9];
    while (i >= 0) {
        *dst-- = space;
        i--;
    }
    g_Commu02SavedBgm = g_SndBGMId;
    cues              = g_SelectionSepSlots + g_SndBGMId * 4;
    sequences         = g_SelectionSequences + g_SndBGMId * 4;
    SND_SeqStop(*cues, *sequences);
    SND_BGMRequest(BGM_COMMU02);
    D_801F294D += 1;
}

/* func_801D0D54 */
MATCH void FairyCasino_PlayBgm(void) {
    if (EMI_IsReady() != 0) {
        SND_BGMPlay(BGM_COMMU02, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        D_801F294D = 0;
        D_801F294C += 1;
    }
}

/* func_801D0DA4 */
MATCH void FairyCasino_HighLowRunRound(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step1StepRoutines, D_801F294D);
}

/* func_801D0DE0 */
MATCH void FairyCasino_HighLowOpenBetWindows(void) {
    s8 count;
    u8 check;

    if (D_801F294E == 0) {
        g_Commu02Tick = 4;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        D_801F294E += 1;
        return;
    }
    count         = g_Commu02Tick - 1;
    g_Commu02Tick = count;
    FairyCasino_DrawZennyWindow(0x6E - ((count & BYTE_MASK) * 0x28), 0x48);
    FairyCasino_DrawValueWindow(0x6E - ((u8)g_Commu02Tick * 0x28), 0x74, 1);
    check = g_Commu02Tick;
    if (check == 0) {
        MESSAGE_START_WAIT(MSG_AREA175_ASK_HOW_MUCH_BET);
        g_CasinoStake      = 0;
        g_Commu02Selection = 0;
        D_801F294E         = 0;
        D_801F294D += 1;
    }
}

/* func_801D0EEC */
MATCH void FairyCasino_HighLowWaitBetMessage(void) {
    FairyCasino_DrawZennyWindow(0x6E, 0x48);
    FairyCasino_DrawValueWindow(0x6E, 0x74, 1);
    if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
        D_801F294D += 1;
    }
}

/* func_801D0F4C */
MATCH void FairyCasino_HighLowRunBet(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step1Sub2StepRoutines, D_801F294E);
}
