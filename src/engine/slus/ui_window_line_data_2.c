#include "engine/slus/slus.h"

const StepHandlers8 g_UIMessageStateStepHandlers = {
    {
     GUEST_FN(UI_MessageRunScript),
     GUEST_FN(UI_MessageTickChoiceTimer),
     GUEST_FN(UI_MessageUpdateEnd),
     GUEST_FN(UI_MessageUpdatePage),
     GUEST_FN(UI_MessageRunChoice),
     GUEST_FN(UI_MessageUpdateScrollChoice),
     GUEST_FN(UI_MessageResumeScript),
     GUEST_FN(UI_MessageUpdateBoxEnd),
     }
};

const StepHandlers8 g_UIMessageChoiceStateStepHandlers = {
    {
     GUEST_FN(UI_MessageWaitInput),
     GUEST_FN(UI_MessageOpenChoice),
     GUEST_FN(UI_MessageWaitChoiceReady),
     GUEST_FN(UI_MessageUpdateChoiceInput),
     GUEST_FN(UI_MessageToggleChoiceWindow),
     GUEST_FN(UI_MessageDispatchAnswerStep),
     GUEST_FN(UI_MessageRestartRequest),
     GUEST_FN(UI_MessageEndAfterChoice),
     }
};

const StepHandlers6 g_UIMessageScrollStateStepHandlers = {
    {
     GUEST_FN(UI_MessageClosePanel),
     GUEST_FN(UI_MessageWaitChoiceOpen),
     GUEST_FN(UI_MessageScrollChoice),
     GUEST_FN(UI_MessageUpdateStepCloseChoice),
     GUEST_FN(UI_MessageWaitChoiceClosed),
     GUEST_FN(UI_MessagePhaseEnd),
     }
};

const ModeHandlers6 g_UIMessageChoiceModeHandlers = {
    {
     GUEST_FN(UI_MessageChoiceIdle),
     GUEST_FN(UI_MessageUpdateChoice),
     GUEST_FN(UI_MessageChoiceRampUpdate),
     GUEST_FN(UI_MessageChoiceRampUpdate),
     GUEST_FN(UI_MessageChoiceBob),
     GUEST_FN(UI_MessageChoiceShiftUpdate),
     }
};

const StepHandlers16 g_UIMessageStepHandlers = {
    {
     GUEST_FN(UI_MessageAnswerSet0),
     GUEST_FN(UI_MessageAnswerSet1),
     GUEST_FN(UI_MessageAnswerSet2),
     GUEST_FN(UI_MessageAnswerSet3),
     GUEST_FN(UI_MessageAnswerSet4),
     GUEST_FN(UI_MessageAnswerSet5),
     GUEST_FN(UI_MessageAnswerSet6),
     GUEST_FN(UI_MessageAnswerSet7),
     GUEST_FN(UI_MessageAnswerSet8),
     GUEST_FN(UI_MessageAnswerSet9),
     GUEST_FN(UI_MessageAnswerSet10),
     GUEST_FN(UI_MessageAnswerSet11),
     GUEST_FN(UI_MessageAnswerSet12),
     GUEST_FN(UI_MessageAnswerSet13),
     GUEST_FN(UI_MessageAnswerSet14),
     GUEST_FN(UI_MessageAnswerSet15),
     }
};

const CallbackHandlers9 g_UIPanels = {
    {
     GUEST_FN(UI_MessageUpdatePanel),
     GUEST_FN(func_801D2F9C),
     GUEST_FN(func_80199558),
     GUEST_FN(func_801E9074),
     GUEST_FN(func_801EFD98),
     GUEST_FN(func_800B0180),
     GUEST_FN(func_801E8D14),
     GUEST_FN(func_801E27BC),
     GUEST_FN(func_800B2088),
     }
};

/* D_80149B30 */
const ModeHandlers3 g_UIMessagePanelModeHandlers = {
    {
     GUEST_FN(UI_MessageUpdateWindow),
     GUEST_FN(UI_MessageUpdateChoicePanel),
     GUEST_FN(UI_MessageUpdatePresetPanel),
     }
};
/* D_80149B3C */
const StepHandlers5 g_UIMessageWindowStepHandlers = {
    {
     GUEST_FN(UI_MessageOpenPanel),
     GUEST_FN(UI_MessageGrowPanel),
     GUEST_FN(UI_MessageDrawPanel),
     GUEST_FN(UI_MessageShrinkPanel),
     GUEST_FN(UI_PanelClose),
     }
};
/* D_80149B50 */
const StepHandlers5 g_UIMessageChoiceStepHandlers = {
    {
     GUEST_FN(UI_MessageOpenChoicePanel),
     GUEST_FN(UI_MessageGrowPanel),
     GUEST_FN(UI_MessageDrawChoicePanel),
     GUEST_FN(UI_MessageShrinkPanel),
     GUEST_FN(UI_MessageReleasePanel),
     }
};
/* D_80149B64 */
const StepHandlers5 g_UIMessagePresetStepHandlers = {
    {
     GUEST_FN(UI_MessageOpenPresetPanel),
     GUEST_FN(UI_MessageGrowPanel),
     GUEST_FN(UI_MessageDrawPresetPanel),
     GUEST_FN(UI_MessageShrinkPanel),
     GUEST_FN(UI_MessageReleasePanel),
     }
};
