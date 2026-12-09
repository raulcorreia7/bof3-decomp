#include "engine/slus/slus.h"

const StepHandlers8 g_UIMessageStateStepHandlers = {
    {
     GUEST_CELL(UI_MessageRunScript),
     GUEST_CELL(UI_MessageTickChoiceTimer),
     GUEST_CELL(UI_MessageUpdateEnd),
     GUEST_CELL(UI_MessageUpdatePage),
     GUEST_CELL(UI_MessageRunChoice),
     GUEST_CELL(UI_MessageUpdateScrollChoice),
     GUEST_CELL(UI_MessageResumeScript),
     GUEST_CELL(UI_MessageUpdateBoxEnd),
     }
};

const StepHandlers8 g_UIMessageChoiceStateStepHandlers = {
    {
     GUEST_CELL(UI_MessageWaitInput),
     GUEST_CELL(UI_MessageOpenChoice),
     GUEST_CELL(UI_MessageWaitChoiceReady),
     GUEST_CELL(UI_MessageUpdateChoiceInput),
     GUEST_CELL(UI_MessageToggleChoiceWindow),
     GUEST_CELL(UI_MessageDispatchAnswerStep),
     GUEST_CELL(UI_MessageRestartRequest),
     GUEST_CELL(UI_MessageEndAfterChoice),
     }
};

const StepHandlers6 g_UIMessageScrollStateStepHandlers = {
    {
     GUEST_CELL(UI_MessageClosePanel),
     GUEST_CELL(UI_MessageWaitChoiceOpen),
     GUEST_CELL(UI_MessageScrollChoice),
     GUEST_CELL(UI_MessageUpdateStepCloseChoice),
     GUEST_CELL(UI_MessageWaitChoiceClosed),
     GUEST_CELL(UI_MessagePhaseEnd),
     }
};

const ModeHandlers6 g_UIMessageChoiceModeHandlers = {
    {
     GUEST_CELL(UI_MessageChoiceIdle),
     GUEST_CELL(UI_MessageUpdateChoice),
     GUEST_CELL(UI_MessageChoiceRampUpdate),
     GUEST_CELL(UI_MessageChoiceRampUpdate),
     GUEST_CELL(UI_MessageChoiceBob),
     GUEST_CELL(UI_MessageChoiceShiftUpdate),
     }
};

const StepHandlers16 g_UIMessageStepHandlers = {
    {
     GUEST_CELL(UI_MessageAnswerSet0),
     GUEST_CELL(UI_MessageAnswerSet1),
     GUEST_CELL(UI_MessageAnswerSet2),
     GUEST_CELL(UI_MessageAnswerSet3),
     GUEST_CELL(UI_MessageAnswerSet4),
     GUEST_CELL(UI_MessageAnswerSet5),
     GUEST_CELL(UI_MessageAnswerSet6),
     GUEST_CELL(UI_MessageAnswerSet7),
     GUEST_CELL(UI_MessageAnswerSet8),
     GUEST_CELL(UI_MessageAnswerSet9),
     GUEST_CELL(UI_MessageAnswerSet10),
     GUEST_CELL(UI_MessageAnswerSet11),
     GUEST_CELL(UI_MessageAnswerSet12),
     GUEST_CELL(UI_MessageAnswerSet13),
     GUEST_CELL(UI_MessageAnswerSet14),
     GUEST_CELL(UI_MessageAnswerSet15),
     }
};

const CallbackHandlers9 g_UIPanels = {
    {
     GUEST_CELL(UI_MessageUpdatePanel),
     GUEST_CELL(func_801D2F9C),
     GUEST_CELL(func_80199558),
     GUEST_CELL(func_801E9074),
     GUEST_CELL(func_801EFD98),
     GUEST_CELL(func_800B0180),
     GUEST_CELL(func_801E8D14),
     GUEST_CELL(func_801E27BC),
     GUEST_CELL(func_800B2088),
     }
};

/* D_80149B30 */
const ModeHandlers3 g_UIMessagePanelModeHandlers = {
    {
     GUEST_CELL(UI_MessageUpdateWindow),
     GUEST_CELL(UI_MessageUpdateChoicePanel),
     GUEST_CELL(UI_MessageUpdatePresetPanel),
     }
};
/* D_80149B3C */
const StepHandlers5 g_UIMessageWindowStepHandlers = {
    {
     GUEST_CELL(UI_MessageOpenPanel),
     GUEST_CELL(UI_MessageGrowPanel),
     GUEST_CELL(UI_MessageDrawPanel),
     GUEST_CELL(UI_MessageShrinkPanel),
     GUEST_CELL(UI_PanelClose),
     }
};
/* D_80149B50 */
const StepHandlers5 g_UIMessageChoiceStepHandlers = {
    {
     GUEST_CELL(UI_MessageOpenChoicePanel),
     GUEST_CELL(UI_MessageGrowPanel),
     GUEST_CELL(UI_MessageDrawChoicePanel),
     GUEST_CELL(UI_MessageShrinkPanel),
     GUEST_CELL(UI_MessageReleasePanel),
     }
};
/* D_80149B64 */
const StepHandlers5 g_UIMessagePresetStepHandlers = {
    {
     GUEST_CELL(UI_MessageOpenPresetPanel),
     GUEST_CELL(UI_MessageGrowPanel),
     GUEST_CELL(UI_MessageDrawPresetPanel),
     GUEST_CELL(UI_MessageShrinkPanel),
     GUEST_CELL(UI_MessageReleasePanel),
     }
};
