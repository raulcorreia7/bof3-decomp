#include "slus.h"

const MessageStateStepRoutines g_UIMessageStateStepRoutines = {{
    UI_MessageRunScript,
    UI_MessageTickChoiceTimer,
    UI_MessageRunEnd,
    UI_MessageRunPage,
    UI_MessageRunChoice,
    UI_MessageRunScrollChoice,
    UI_MessageResumeScript,
    UI_MessageRunBoxEnd,
}};

const MessageStateStepRoutines g_UIMessageChoiceStateStepRoutines = {{
    UI_MessageWaitInput,
    UI_MessageOpenChoice,
    UI_MessageWaitChoiceReady,
    UI_MessageUpdateChoiceInput,
    UI_MessageToggleChoiceWindow,
    UI_MessageDispatchAnswerStep,
    UI_MessageRestartRequest,
    UI_MessageEndAfterChoice,
}};

const MessageChoiceStepRoutines g_UIMessageScrollStateStepRoutines = {{
    UI_MessageClosePanel,
    UI_MessageWaitChoiceOpen,
    UI_MessageScrollChoice,
    UI_MessageRunStepCloseChoice,
    UI_MessageWaitChoiceClosed,
    func_8015102C,
}};
