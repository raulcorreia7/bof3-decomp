#include "area033_13.h"

Callback D_801F4F64[5]            = {func_801F2F94, func_801F3020, Area_WidenActor, Area_RequestRestartOnEntryChange, Actor_ZoomOut};
Callback g_AreaModeHandlers[2]    = {Actor_NextStep, Area_RunStepAndSubStep_801F33D4};
Callback g_AreaStepHandlers[4]    = {Actor_SlideScreenLeft, Actor_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
Callback g_AreaSubStepHandlers[4] = {Actor_SetScreenBottom, Area_HudBoxSlideIn, Area_HudBoxHold, Area_HudBoxSlideOut};
