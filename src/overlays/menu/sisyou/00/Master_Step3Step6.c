#include "sisyou_00.h"

/* func_801D30C4 */
MATCH void Master_Step3Step6(void) {
    u8* state = &g_GameStateIndex;

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_ENROLLED_MORE_QUERY);
}
