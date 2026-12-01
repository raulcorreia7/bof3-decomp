#include "area087_13.h"

Callback D_801F5734[5]            = {func_801F3094, func_801F3120, Area_WidenActor, Area_RequestRestartOnEntryChange, Actor_ZoomOut};
Callback g_AreaModeHandlers[2]    = {Actor_NextStep, Area_RunStepAndSubStep_801F34D4};
Callback g_AreaStepHandlers[4]    = {Actor_SlideScreenLeft, Actor_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
Callback g_AreaSubStepHandlers[4] = {Actor_SetScreenBottom, Area_RaiseHUDBanner, Area_CountHUDBannerHold, Area_StepHUDBannerDown};
