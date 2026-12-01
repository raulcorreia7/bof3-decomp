#include "magic006_03.h"

StepHandlers6 g_BMagicMindSwordBladeStepHandlers = {
    {BMagic_MindSwordBladeAppear, BMagic_MindSwordBladeSpin, func_801EF0B8, BMagic_MindSwordBladeFly, BMagic_MindSwordBladeBurst, Effect_TickOnTimerZero}};
StepHandlers3 g_BMagicMindSwordSparkStepHandlers = {{BMagic_MindSwordSparkStart, BMagic_MindSwordSparkGrow, Effect_CountDownTimer}};
StepHandlers4 g_BMagicMindSwordFlashStepHandlers = {{func_801F05A4, BMagic_MindSwordFlashGrow, Effect_NextStepOnLastTick, Effect_TickOnTimerZero_801F0684}};
