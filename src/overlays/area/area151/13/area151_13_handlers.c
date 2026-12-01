#include "area151_13.h"

Callback D_801F542C[5]            = {WorldMap_StartScene, func_801F305C, Area_WidenActor, Area_RequestRestartOnEntryChange, Actor_ZoomOut};
Callback g_AreaModeHandlers[2]    = {Actor_NextStep, Area_RunStepAndSubStep_801F3410};
Callback g_AreaStepHandlers[4]    = {Actor_SlideScreenLeft, Actor_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
Callback g_AreaSubStepHandlers[4] = {Actor_SetScreenBottom, Area_RaiseHUDBanner, Area_CountHUDBannerHold, Area_StepHUDBannerDown};
