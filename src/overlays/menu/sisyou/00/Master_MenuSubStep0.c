#include "sisyou_00.h"

/* Bit-array base owned by the main executable; only its address is taken. */

/* Panel-lock flag owned by the main executable. */

/* FAKE: retail materializes the byte address at each read; the record member reuses one. */
/* func_801D26C4 */
MATCH void Master_MenuSubStep0(void) {
    SYS_SetFlag(D_8014554C, g_SceneEventSelection);
    MESSAGE_START_WAIT(g_MenuMasterMessageIds[g_SceneEventSelection]);
    g_MenuMasterSubStep++;
}
