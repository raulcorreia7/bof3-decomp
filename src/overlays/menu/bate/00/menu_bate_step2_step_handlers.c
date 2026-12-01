#include "bate_00.h"

Callback g_MenuBateStep2StepHandlers[3]     = {Menu_RunBateStep2Sub0, Menu_RunBateStep2Sub1, Menu_RunBateStep2Sub2};
Callback g_MenuBateStep2Sub0StepHandlers[3] = {Menu_StartFadeIn, func_801D0EE4, func_801D0F70};
Callback g_MenuBateStep2Sub1StepHandlers[2] = {func_801D1044, Menu_BateEquipChooseItem};
