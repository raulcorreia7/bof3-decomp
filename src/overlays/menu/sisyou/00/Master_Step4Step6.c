#include "sisyou_00.h"

/* func_801D3714 */
MATCH void Master_Step4Step6(void) {
    u8* state = &g_GameStateIndex;

    MasterMenuRequestMasterMessage(state, MASTER_MESSAGE_DISMISSED_MORE_QUERY);
}
