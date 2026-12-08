#include "scena03_00.h"

/* D_801FD038 */
Callback g_SceneWyndiaCellHandlers[1] = {
    Scene_PromptBoumoreBurst,
};

/* D_801FD03C */
Callback g_Scenario03RunHandlers[2] = {
    Party_ResetToRyuYoung,
    Party_JoinNinaYoung,
};

/* D_801FD044 */
Callback g_Scenario03DispatchHandlers[1] = {
    Scene_RemoveNina,
};
