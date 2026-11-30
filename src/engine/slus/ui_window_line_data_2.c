#include "engine/slus/slus.h"

#include "slus.h"

const StepRoutines8 g_UIMessageStateStepRoutines = {{
    UI_MessageRunScript,
    UI_MessageTickChoiceTimer,
    UI_MessageRunEnd,
    UI_MessageRunPage,
    UI_MessageRunChoice,
    UI_MessageRunScrollChoice,
    UI_MessageResumeScript,
    UI_MessageRunBoxEnd,
}};

const StepRoutines8 g_UIMessageChoiceStateStepRoutines = {{
    UI_MessageWaitInput,
    UI_MessageOpenChoice,
    UI_MessageWaitChoiceReady,
    UI_MessageUpdateChoiceInput,
    UI_MessageToggleChoiceWindow,
    UI_MessageDispatchAnswerStep,
    UI_MessageRestartRequest,
    UI_MessageEndAfterChoice,
}};

const StepRoutines6 g_UIMessageScrollStateStepRoutines = {{
    UI_MessageClosePanel,
    UI_MessageWaitChoiceOpen,
    UI_MessageScrollChoice,
    UI_MessageRunStepCloseChoice,
    UI_MessageWaitChoiceClosed,
    func_8015102C,
}};

#include "slus.h"

const StepRoutines6 g_UIMessageChoiceModeRoutines = {{
    UI_MessageChoiceIdle,
    UI_MessageUpdateChoice,
    UI_MessageChoiceRampRun,
    UI_MessageChoiceRampRun,
    (Callback)0x80151C00u,
    UI_MessageChoiceShiftRun,
}};

#include "slus.h"

const StepRoutines16 g_UIMessageStepRoutines = {{
    UI_MessageAnswerSet0,
    UI_MessageAnswerSet1,
    UI_MessageAnswerSet2,
    UI_MessageAnswerSet3,
    UI_MessageAnswerSet4,
    UI_MessageAnswerSet5,
    UI_MessageAnswerSet6,
    UI_MessageAnswerSet7,
    UI_MessageAnswerSet8,
    UI_MessageAnswerSet9,
    UI_MessageAnswerSet10,
    UI_MessageAnswerSet11,
    UI_MessageAnswerSet12,
    UI_MessageAnswerSet13,
    UI_MessageAnswerSet14,
    UI_MessageAnswerSet15,
}};

#include "slus.h"

const MenuPanelFuncs g_UIPanels = {{
    UI_MessageUpdatePanel,
    (Callback)0x801D2F9Cu,
    (Callback)0x80199558u,
    (Callback)0x801E9074u,
    (Callback)0x801EFD98u,
    (Callback)0x800B0180u,
    (Callback)0x801E8D14u,
    (Callback)0x801E27BCu,
    (Callback)0x800B2088u,
}};

#include "slus.h"

const struct ModeRoutines3 g_UIMessagePanelModeRoutines  = {{
    UI_MessageUpdateWindow,
    UI_MessageUpdateChoicePanel,
    UI_MessageUpdatePresetPanel,
}};
const struct StepRoutines5 g_UIMessageWindowStepRoutines = {{
    UI_MessageOpenPanel,
    UI_MessageGrowPanel,
    UI_MessageDrawPanel,
    UI_MessageShrinkPanel,
    UI_PanelClose,
}};
const struct StepRoutines5 g_UIMessageChoiceStepRoutines = {{
    UI_MessageOpenChoicePanel,
    UI_MessageGrowPanel,
    UI_MessageDrawChoicePanel,
    UI_MessageShrinkPanel,
    UI_MessageReleasePanel,
}};
const struct StepRoutines5 g_UIMessagePresetStepRoutines = {{
    UI_MessageOpenPresetPanel,
    UI_MessageGrowPanel,
    UI_MessageDrawPresetPanel,
    UI_MessageShrinkPanel,
    UI_MessageReleasePanel,
}};
