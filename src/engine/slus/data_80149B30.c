#include "slus.h"

const struct ModeRoutines3 g_UIMessagePanelModeRoutines = {{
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
