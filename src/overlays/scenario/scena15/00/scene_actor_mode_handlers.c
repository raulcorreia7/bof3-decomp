#include "scena15_00.h"

Callback g_SceneActorModeHandlers[4] = {func_801F783C, Scene_DarkenRun, Scene_TintFadeOutStep, Scene_ModeIdle_801F79BC};
Callback D_801FE5A0[4]               = {func_801F7AEC, Scene_GlowFollow, Scene_GlowFadeIn, Scene_GlowFadeOut};
Callback D_801FE5B0[4]               = {Scene_PartySetup, Scene_TintFadeInStep, Scene_DarkenPartyRun, func_801F8618};
Callback D_801FE5C0[3]               = {func_801F87F8, func_801F8874, func_801F8930};
Callback D_801FE5CC[7]               = {Scene_BandStart, Scene_BandGrow, Scene_BandFlash, func_801F8D30, func_801F8EA8, Scene_BandShrink, Scene_ClearActor};
