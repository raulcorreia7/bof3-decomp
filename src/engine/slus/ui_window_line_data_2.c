#include "engine/slus/slus.h"

#include "slus.h"

const UIMessageStateStepHandlers g_UIMessageStateStepHandlers = {{
    UI_MessageRunScript,
    UI_MessageTickChoiceTimer,
    UI_MessageUpdateEnd,
    UI_MessageUpdatePage,
    UI_MessageRunChoice,
    UI_MessageUpdateScrollChoice,
    UI_MessageResumeScript,
    UI_MessageUpdateBoxEnd,
}};

const UIMessageStateStepHandlers g_UIMessageChoiceStateStepHandlers = {{
    UI_MessageWaitInput,
    UI_MessageOpenChoice,
    UI_MessageWaitChoiceReady,
    UI_MessageUpdateChoiceInput,
    UI_MessageToggleChoiceWindow,
    UI_MessageDispatchAnswerStep,
    UI_MessageRestartRequest,
    UI_MessageEndAfterChoice,
}};

const UIMessageScrollStepHandlers g_UIMessageScrollStateStepHandlers = {{
    UI_MessageClosePanel,
    UI_MessageWaitChoiceOpen,
    UI_MessageScrollChoice,
    UI_MessageUpdateStepCloseChoice,
    UI_MessageWaitChoiceClosed,
    func_8015102C,
}};

#include "slus.h"

const UIMessageChoiceModeHandlers g_UIMessageChoiceModeHandlers = {{
    UI_MessageChoiceIdle,
    UI_MessageUpdateChoice,
    UI_MessageChoiceRampUpdate,
    UI_MessageChoiceRampUpdate,
    (Callback)0x80151C00u,
    UI_MessageChoiceShiftUpdate,
}};

#include "slus.h"

const UIMessageStepHandlers g_UIMessageStepHandlers = {{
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

/* D_80149B30 */
const UIMessagePanelModeHandlers g_UIMessagePanelModeHandlers  = {{
    UI_MessageUpdateWindow,
    UI_MessageUpdateChoicePanel,
    UI_MessageUpdatePresetPanel,
}};
/* D_80149B3C */
const UIMessagePanelStepHandlers g_UIMessageWindowStepHandlers = {{
    UI_MessageOpenPanel,
    UI_MessageGrowPanel,
    UI_MessageDrawPanel,
    UI_MessageShrinkPanel,
    UI_PanelClose,
}};
/* D_80149B50 */
const UIMessagePanelStepHandlers g_UIMessageChoiceStepHandlers = {{
    UI_MessageOpenChoicePanel,
    UI_MessageGrowPanel,
    UI_MessageDrawChoicePanel,
    UI_MessageShrinkPanel,
    UI_MessageReleasePanel,
}};
/* D_80149B64 */
const UIMessagePanelStepHandlers g_UIMessagePresetStepHandlers = {{
    UI_MessageOpenPresetPanel,
    UI_MessageGrowPanel,
    UI_MessageDrawPresetPanel,
    UI_MessageShrinkPanel,
    UI_MessageReleasePanel,
}};
