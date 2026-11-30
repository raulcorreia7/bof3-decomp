#include "area068_13.h"

Callback D_801F3FF4[] = {
    func_801F2C48,
    func_801F2C6C,
    func_801F2CF8,
    func_801F2D88,
};

Callback g_AreaModeHandlers[] = {
    Well_Begin,
    Well_LowerReady,
    Area_DoNothing,
    Well_LowerCount,
    Well_LowerRepeat,
    Area_DoNothing_801F304C,
    Area_DoNothing_801F3054,
    Area_DoNothing_801F305C,
    Area_DoNothing_801F3064,
    Area_DoNothing_801F306C,
    Well_EndLowering,
    Well_ReadSwishInput,
    func_801F32CC,
    Well_StepSwish,
    Area_DoNothing_801F3530,
    Well_BeginRaise,
    Well_RaiseReady,
    (Callback)Well_RaiseCount,
    Well_RaiseRepeat,
    Area_DoNothing_801F375C,
    Well_TestRaiseCount,
    func_801F37BC,
    func_801F37F0,
};
