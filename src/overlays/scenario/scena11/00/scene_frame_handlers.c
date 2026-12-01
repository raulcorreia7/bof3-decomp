#include "scena11_00.h"

Callback g_SceneFrameHandlers[3]  = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
Callback g_SceneStateHandlers[10] = {Scene_ModeIdle,          Scene_ZigBoatPart1Run, Scene_ZigBoatPart2Run, Scene_ShisuIngredientsRun, Scene_IngredientHuntRun, Scene_CafeRun, Scene_ParchPart1Run,
                                     Scene_ModeIdle_801F917C, func_801F9184,         func_801FA3A4};
