#include "area088_13.h"

Callback D_801F61A0[5]            = {func_801F3BC4, func_801F3C50, Area_WidenActor, Area_RequestRestartOnEntryChange, Actor_ZoomOut};
Callback D_801F61B4[2]            = {Actor_NextStep, Area_RunStepAndSubStep_801F4004};
Callback g_AreaStepHandlers[4]    = {Actor_SlideScreenLeft, Actor_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
Callback g_AreaSubStepHandlers[4] = {Actor_SetScreenBottom, Area_RaiseHUDBanner, Area_CountHUDBannerHold, Area_StepHUDBannerDown};
