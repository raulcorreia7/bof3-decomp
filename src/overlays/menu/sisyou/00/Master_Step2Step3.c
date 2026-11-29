#include "sisyou_00.h"

/* func_801D29C8 */
MATCH void Master_Step2Step3(void) {
    u8* state = &g_GameStateIndex;

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_ALL_ENROLLED_QUERY);
}
