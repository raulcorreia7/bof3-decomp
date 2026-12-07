#include "area151_13.h"

Callback D_801F542C[5]            = {Area_WorldMapStartScene, func_801F305C, Area_WidenActor, Area_RequestRestartOnEntryChange, Area_ActorZoomOut};
Callback g_AreaModeHandlers[2]    = {Area_ActorNextStep, Area_RunStepAndSubStep_801F3410};
Callback g_AreaStepHandlers[4]    = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
Callback g_AreaSubStepHandlers[4] = {Area_SetScreenBottom, Area_RaiseHUDBanner, Area_CountHUDBannerHold, Area_StepHUDBannerDown};
