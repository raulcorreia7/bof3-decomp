#include "scena03_00.h"

/* D_801FD038 */
GuestCallback g_SceneWyndiaCellHandlers[1] = {
    GUEST_CELL(Scene_PromptBoumoreBurst),
};

/* D_801FD03C */
GuestCallback g_Scenario03RunHandlers[2] = {
    GUEST_CELL(Party_ResetToRyuYoung),
    GUEST_CELL(Party_JoinNinaYoung),
};

/* D_801FD044 */
GuestCallback g_Scenario03DispatchHandlers[1] = {
    GUEST_CELL(Scene_RemoveNina),
};
