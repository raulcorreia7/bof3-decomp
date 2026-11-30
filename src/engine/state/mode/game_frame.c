/* The frame run of the scene, menu, ability menu and shisu modes. */
#include "engine/game/00/game_00.h"

/* func_80199308 */
MATCH void Game_RunSceneFrame(void) {
    Party_RunFrame();
    Camera_Update();
    func_80167910();
    Area_UpdateParty();
    func_801BDAB8();
    func_80167E00();
    Actor_DispatchAll();
    Actor_PaletteFadesApply();
    Area_SceneDraw();
}

/* func_80199368 */
MATCH void Game_MenuUpdateFrame(void) {
    Game_ScenarioUpdate();
    Menu_DispatchStep();
    UI_PanelUpdateTasks();
}

MATCH void func_80199398(void) {
    Camera_Update();
    Area_UpdateParty();
    func_801BDAB8();
    Area_QueueActors();
    Actor_DispatchAll();
    Area_SceneDraw();
    UI_PanelUpdateTasks();
    Shop_DispatchStep();
}

/* func_801993F0 */
MATCH void Game_AbilityMenuUpdateFrame(void) {
    func_801D0D9C();
    UI_PanelUpdateTasks();
}

/* func_80199418 */
MATCH void Game_ShisuUpdateFrame(void) {
    func_801D0D80();
    UI_PanelUpdateTasks();
}
