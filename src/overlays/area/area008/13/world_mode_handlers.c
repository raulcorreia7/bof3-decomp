#include "area008_13.h"

Callback g_AreaModeRoutines[10] = {
    Area_TrialStart,    Area_TrialBegin, Area_TrialWaitPose4, Area_TrialCountdown,          Area_DrawSelectMode,
    Area_TrialCooldown, Area_TrialHit,   Area_TrialWaitPose8, Area_DrawSelectMode_801F317C, Area_TrialEnd,
};
Callback D_801F46B0[15] = {
    Area_TargetStart, Area_TargetArm,          Area_TargetCue,    Area_TargetStrike, Area_TargetWaitPose2, Area_TargetRearm,        Area_DoNothing, Area_TargetWaitPose8,
    func_801F36DC,    Area_DoNothing_801F37B4, Area_TargetRecoil, func_801F385C,     func_801F38DC,        Area_DoNothing_801F39B4, Area_TargetEnd,
};
Callback g_AreaMode2Routines[3] = {
    Area_TimerStart,
    Area_TimerTick,
    func_801F3BB4,
};
