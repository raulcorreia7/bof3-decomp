#include "sisyou_00.h"

/* func_801D282C */
MATCH void Master_Step2Step1(void) {
    u8* state = &g_GameStateIndex;

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_OFFER_REPLY);
}
