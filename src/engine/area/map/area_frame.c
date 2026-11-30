/* The area frame and the loading frame. */
#include "engine/game/00/game_00.h"

MATCH void Area_RunFrame(void) {
    func_801C57F4();
    func_8015A7E8();
    Party_RunFrame();
    Actor_RunInteractions();
    Camera_Update();
    Area_UpdateParty();
    func_801BDAB8();
    Area_QueueActors();
    Actor_DispatchAll();
    GFX_PaletteUpdateAnimations();
    Actor_PaletteFadesApply();
    Area_SceneDraw();
}

MATCH void func_80199230(void) {
    Game_ScenarioUpdate();
    UI_PanelUpdateTasks();
    func_801C57F4();
    func_8015A7E8();
    Party_RunFrame();
    Actor_RunInteractions();
    Camera_Update();
    Area_UpdateParty();
    func_801BDAB8();
    Area_QueueActors();
    Actor_DispatchAll();
    GFX_PaletteUpdateAnimations();
    Actor_PaletteFadesApply();
    Area_SceneDraw();
}

MATCH void Area_RunLoadingFrame(void) {
    Camera_Update();
    Area_UpdateParty();
    func_801BDAB8();
    Area_QueueActors();
    Actor_DispatchAll();
    Actor_PaletteFadesApply();
    Area_SceneDraw();
}
